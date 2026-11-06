#include "alexgordon/bitmap_font.hpp"
#include "alexgordon/level_scene.hpp"
#include <algorithm>
#include <charconv>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace ag {
namespace {
struct Value {std::string text;std::vector<Value> list;bool sequence=false,quoted=false;};
class Parser {
    std::string input_,name_;std::size_t pos_=0,nodes_=0;ReaderLimits limits_;
    std::map<std::string,Value> defs_;
    [[noreturn]] void fail(const std::string& why)const {throw std::runtime_error(name_+":"+std::to_string(pos_)+": "+why);}
    void skip(){while(pos_<input_.size()){
        if(input_[pos_]==' '||input_[pos_]=='\t'||input_[pos_]=='\r'||input_[pos_]=='\n'){++pos_;continue;}
        if(input_.compare(pos_,2,"//")==0){while(pos_<input_.size()&&input_[pos_]!='\n')++pos_;continue;}break;}}
    Value value(std::size_t depth=0){skip();if(depth>limits_.depth||++nodes_>limits_.properties)fail("value/depth budget");
        if(pos_==input_.size())fail("truncated value");
        Value v;char c=input_[pos_++];
        if(c=='('){v.sequence=true;skip();while(pos_<input_.size()&&input_[pos_]!=')'){
            v.list.push_back(value(depth+1));skip();if(pos_<input_.size()&&input_[pos_]==','){++pos_;skip();if(pos_==input_.size()||input_[pos_]==')')fail("trailing comma");}
            else if(pos_==input_.size()||input_[pos_]!=')')fail("expected comma or closing parenthesis");}
            if(pos_==input_.size())fail("unclosed list");
            ++pos_;return v;}
        if(c=='\''||c=='"'){v.quoted=true;while(pos_<input_.size()&&input_[pos_]!=c){if(input_[pos_]=='\r'||input_[pos_]=='\n'||input_[pos_]==0)fail("invalid quoted string");if(input_[pos_]=='\\'){++pos_;if(pos_==input_.size())fail("truncated escape");}v.text+=input_[pos_++];}
            if(pos_==input_.size())fail("unclosed quote");
            ++pos_;return v;}
        --pos_;while(pos_<input_.size()) {c=input_[pos_];if(c==' '||c=='\t'||c=='\r'||c=='\n'||c==';'||c==','||c=='('||c==')')break;v.text+=c;++pos_;}
        if(v.text.empty())fail("unexpected token");
        return v;}
    Value expand(const Value& v)const {if(v.sequence||v.quoted)return v;auto p=defs_.find(v.text);return p==defs_.end()?v:p->second;}
    int number(const Value& v)const {if(v.sequence||v.text.empty())fail("expected integer");int n=0;auto r=std::from_chars(v.text.data(),v.text.data()+v.text.size(),n);
        if(r.ec!=std::errc{}||r.ptr!=v.text.data()+v.text.size()||n < -1000000||n>1000000)fail("integer out of range");
        return n;}
    std::vector<Value> list(const Value& v)const {auto a=expand(v);if(!a.sequence)fail("expected list");return a.list;}
    std::string scalar(const Value& v)const {if(v.sequence)fail("expected scalar");return v.text;}
    void tuple(const Value& v,int* dest,std::size_t n)const {const auto a=list(v);if(a.size()!=n)fail("tuple arity");for(std::size_t i=0;i<n;++i)dest[i]=number(a[i]);}
public:
    Parser(const std::vector<std::uint8_t>& b,std::string name,ReaderLimits lim):input_(b.begin(),b.end()),name_(std::move(name)),limits_(lim){
        if(b.empty()||b.size()>lim.bytes)fail("empty input/byte limit");
        if(input_.find('\0')!=std::string::npos)fail("embedded NUL");}
    BitmapFont read(){BitmapFont f;std::size_t commands=0;
        while(true){skip();if(pos_==input_.size())break;if(++commands>limits_.nodes)fail("command budget");std::vector<Value> args;
            while(true){skip();if(pos_==input_.size())fail("missing semicolon");if(input_[pos_]==';'){++pos_;break;}args.push_back(value());}
            if(args.empty())fail("empty command");
            const auto cmd=scalar(args[0]);
            auto arity=[&](std::size_t n){if(args.size()!=n)fail(cmd+" arity");};
            if(cmd=="Define"){arity(3);auto key=scalar(args[1]);if(!defs_.emplace(key,expand(args[2])).second)fail("duplicate definition");continue;}
            if(cmd=="SetDefaultPointSize"){arity(2);f.point_size=number(args[1]);if(f.point_size<=0)fail("invalid point size");continue;}
            if(cmd=="CreateLayer"){arity(2);auto name=scalar(args[1]);if(f.layers.size()>=16)fail("layer limit");for(const auto& l:f.layers)if(l.name==name)fail("duplicate layer");FontLayer l;l.name=name;f.layers.push_back(std::move(l));continue;}
            if(args.size()<3)fail(cmd+" arity");
            auto it=std::find_if(f.layers.begin(),f.layers.end(),[&](const auto& l){return l.name==scalar(args[1]);});
            if(it==f.layers.end())fail("unknown layer");
            auto& l=*it;
            if(cmd=="LayerSetImage"){arity(3);l.image_path=scalar(args[2]);}
            else if(cmd=="LayerSetOffset"){arity(3);int a[2];tuple(args[2],a,2);l.offset_x=a[0];l.offset_y=a[1];}
            else if(cmd=="LayerSetAscent"||cmd=="LayerSetAscentPadding"||cmd=="LayerSetLineSpacingOffset"||cmd=="LayerSetPointSize"||cmd=="LayerSetSpacing"||cmd=="LayerSetHeight"){
                arity(3);const auto n=number(args[2]);if(cmd=="LayerSetAscent")l.ascent=n;else if(cmd=="LayerSetAscentPadding")l.ascent_padding=n;
                else if(cmd=="LayerSetLineSpacingOffset")l.line_spacing_offset=n;else if(cmd=="LayerSetPointSize")l.point_size=n;
                else if(cmd=="LayerSetHeight")l.height=n;else l.spacing=n;}
            else if(cmd=="LayerSetCharWidths"||cmd=="LayerSetImageMap"||cmd=="LayerSetCharOffsets"||cmd=="LayerSetKerningPairs"){
                arity(4);const auto chars=list(args[2]),values=list(args[3]);if(chars.size()!=values.size())fail("parallel list size mismatch");
                for(std::size_t i=0;i<chars.size();++i){auto c=scalar(chars[i]);if(c.size()!=(cmd=="LayerSetKerningPairs"?2U:1U))fail("invalid character slot");
                    const auto slot=static_cast<unsigned char>(c[0]);auto& g=l.glyphs[slot];
                    if(cmd=="LayerSetKerningPairs"){l.kerning[slot*256+static_cast<unsigned char>(c[1])]=number(values[i]);continue;}
                    g.defined=true;if(cmd=="LayerSetCharWidths"){g.width=number(values[i]);if(g.width<0)fail("negative glyph width");}
                    else if(cmd=="LayerSetCharOffsets"){int a[2];tuple(values[i],a,2);g.offset_x=a[0];g.offset_y=a[1];}
                    else {int a[4];tuple(values[i],a,4);g.x=a[0];g.y=a[1];g.w=a[2];g.h=a[3];if(g.x<0||g.y<0||g.w<0||g.h<0)fail("negative image rectangle");}}
            } else fail("unsupported command "+cmd);
        }
        if(f.layers.empty()||f.point_size<=0)fail("missing layers/default point size");
        for(const auto& l:f.layers)if(l.image_path.empty()||l.point_size<=0||l.ascent<0||l.height<0)fail("incomplete/invalid layer");
        if(f.line_height()<=0)fail("invalid line height");
        return f;}
};
double ratio(const BitmapFont& f,const FontLayer& l){return double(f.point_size)/l.point_size;}
int kern(const FontLayer& l,unsigned a,unsigned b){const auto i=l.kerning.find(a*256+b);return i==l.kerning.end()?0:i->second;}
std::vector<unsigned> slots(std::string_view text){
    if(text.size()>16384)throw std::runtime_error("Text byte limit");
    static const auto table=[](){std::map<std::string,unsigned> t;for(unsigned b=1;b<256;++b)if(b!=0x98)t[cp1251(std::string(1,static_cast<char>(b))).utf8]=b;return t;}();
    std::vector<unsigned> out;for(std::size_t i=0;i<text.size();){auto c=static_cast<unsigned char>(text[i]);std::size_t n=c<128?1:(c>=0xc2&&c<=0xdf?2:(c>=0xe0&&c<=0xef?3:(c>=0xf0&&c<=0xf4?4:1)));
        bool valid=i+n<=text.size();for(std::size_t k=1;valid&&k<n;++k)valid=(static_cast<unsigned char>(text[i+k])&0xc0)==0x80;
        if(!valid)n=1;
        const auto p=table.find(std::string(text.substr(i,n)));out.push_back(p==table.end()?256U:p->second);i+=n;}
    return out;
}
unsigned supported(const BitmapFont& f,unsigned c){if(c=='\t')return ' ';if(c=='\r')return '\r';if(c=='\n')return '\n';for(const auto& l:f.layers)if(c<256&&l.glyphs[c].defined)return c;return '?';}
double advance(const BitmapFont& f,unsigned a,unsigned b){double n=0;for(const auto& l:f.layers)n=std::max(n,(l.glyphs[a].width+(b?l.spacing+kern(l,a,b):0))*ratio(f,l));return n;}
double width(const BitmapFont& f,const std::vector<unsigned>& s,std::size_t a,std::size_t b){double n=0;for(auto i=a;i<b;++i)n+=advance(f,s[i],i+1<b?s[i+1]:0);return n;}
}
double BitmapFont::ascent()const{double n=0;for(const auto& l:layers)if(l.point_size>0)n=std::max(n,l.ascent*ratio(*this,l));return n;}
double BitmapFont::ascent_padding()const {
    double n=std::numeric_limits<double>::max();
    for(const auto& l:layers)if(l.point_size>0)n=std::min(n,l.ascent_padding*ratio(*this,l));
    return n==std::numeric_limits<double>::max()?0:n;
}
double BitmapFont::line_height()const{double h=0,spacing=std::numeric_limits<double>::lowest();for(const auto& l:layers){if(l.point_size<=0)continue;int a=l.height;if(!a)for(const auto& g:l.glyphs)a=std::max(a,g.h);h=std::max(h,a*ratio(*this,l));spacing=std::max(spacing,l.line_spacing_offset*ratio(*this,l));}return h+(layers.empty()?0:spacing);}
BitmapFont read_bitmap_font(const std::vector<std::uint8_t>& b,const std::string& name,const ReaderLimits& limits){return Parser(b,name,limits).read();}
BitmapFont load_bitmap_font(const AssetSource& source,const Manifest& manifest,const std::string& id){
    auto e=std::find_if(manifest.entries.begin(),manifest.entries.end(),[&](const auto& v){return v.kind=="Font"&&v.id==id;});
    if(e==manifest.entries.end())throw std::runtime_error("Missing bitmap font: "+id);
    auto f=read_bitmap_font(source.read(e->path),e->path);
    for(auto& l:f.layers){auto p=(std::filesystem::path(e->path).parent_path()/l.image_path).generic_string();l.image=load_map_image(source,p).image;
        for(const auto& g:l.glyphs)if(g.x>l.image->width||g.y>l.image->height||g.w>l.image->width-g.x||g.h>l.image->height-g.y)throw std::runtime_error(e->path+": glyph rectangle outside atlas");}
    return f;
}
TextLayout layout_text(const BitmapFont& f,std::string_view text,const TextStyle& st){
    if(!std::isfinite(st.x)||!std::isfinite(st.y)||!std::isfinite(st.scale)||st.scale<=0||st.scale>100||!std::isfinite(st.max_width)||!std::isfinite(st.line_step)||st.line_step<0)throw std::runtime_error("Invalid text style");
    if(f.layers.empty()||f.line_height()<=0)throw std::runtime_error("Invalid font");
    if(st.clip&&(!std::isfinite(st.clip->x)||!std::isfinite(st.clip->y)||!std::isfinite(st.clip->width)||!std::isfinite(st.clip->height)||st.clip->width<0||st.clip->height<0))throw std::runtime_error("Invalid text clip");
    const double line_step=st.line_step>0?st.line_step:f.line_height();
    TextLayout out;auto chars=slots(text);for(auto& c:chars){const auto d=supported(f,c);if(d!=c)++out.missing_glyphs;c=d;}
    std::vector<std::vector<unsigned>> lines;std::vector<unsigned> line;double line_width=0;
    const auto max=st.max_width>0?st.max_width/st.scale:std::numeric_limits<double>::max();
    for(auto c:chars){if(c=='\r')continue;if(c=='\n'){if(lines.size()>=4096)throw std::runtime_error("Text line limit");lines.push_back(std::move(line));line.clear();line_width=0;continue;}if(!line.empty())line_width+=advance(f,line.back(),c)-advance(f,line.back(),0);line_width+=advance(f,c,0);line.push_back(c);
        if(line.size()>1&&line_width>max){auto p=line.size()-1;while(p>0&&line[p]!=' ')--p;
            if(p>0){lines.emplace_back(line.begin(),line.begin()+p);line.erase(line.begin(),line.begin()+p+1);}
            else {const auto last=line.back();line.pop_back();lines.push_back(std::move(line));line={last};}line_width=width(f,line,0,line.size());}
        if(lines.size()>4096)throw std::runtime_error("Text line limit");
    }
    if(!chars.empty())lines.push_back(std::move(line));
    if(lines.size()>4096)throw std::runtime_error("Text line limit");
    out.lines=lines.size();out.height=out.lines*line_step*st.scale;
    for(std::size_t row=0;row<lines.size();++row){const auto& s=lines[row];double pen=st.x;out.width=std::max(out.width,width(f,s,0,s.size())*st.scale);
        for(std::size_t i=0;i<s.size();++i){const auto c=s[i];for(const auto& l:f.layers){const auto& g=l.glyphs[c];if(g.w<=0||g.h<=0)continue;
            if(!l.image||l.image->width<=0||l.image->height<=0)throw std::runtime_error("Font atlas not loaded");
            const double r=ratio(f,l)*st.scale;
            const double x=pen+(l.offset_x+g.offset_x)*r,y=st.y+row*line_step*st.scale+f.ascent()*st.scale-(l.ascent-l.offset_y-g.offset_y)*r;
            double x0=x,y0=y,x1=x+g.w*r,y1=y+g.h*r;if(st.clip){x0=std::max(x0,st.clip->x);y0=std::max(y0,st.clip->y);x1=std::min(x1,st.clip->x+st.clip->width);y1=std::min(y1,st.clip->y+st.clip->height);}if(x1<=x0||y1<=y0)continue;
            DrawQuad q;q.image=l.image;for(unsigned k=0;k<4;++k){const bool right=k==1||k==2,bottom=k>=2;auto& v=q.vertices[k];const double xx=right?x1:x0,yy=bottom?y1:y0;v.x=static_cast<float>(xx);v.y=static_cast<float>(yy);v.u=static_cast<float>((g.x+(xx-x)/r)/l.image->width);v.v=static_cast<float>((g.y+(yy-y)/r)/l.image->height);v.color=st.color;}if(out.quads.size()>=65536)throw std::runtime_error("Text quad limit");out.quads.push_back(std::move(q));}
            pen+=advance(f,c,i+1<s.size()?s[i+1]:0)*st.scale;}
    }return out;
}
double measure_text(const BitmapFont& f,std::string_view text,double scale){TextStyle st;st.scale=scale;st.clip=TextClip{0,0,0,0};return layout_text(f,text,st).width;}
} // namespace ag
