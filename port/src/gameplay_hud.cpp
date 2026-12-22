#include "alexgordon/gameplay_hud.hpp"
#include "alexgordon/localization.hpp"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace ag {
namespace {
std::string field(const IniFile& ini,const std::string& section,const std::string& key) {
    const auto value=ini.get(section,key);
    if(!value)throw std::runtime_error("HUD missing "+section+"."+key);
    return value->bytes;
}
double nearest_even(double value) {
    const double base=std::floor(value),part=value-base;
    return part<.5?base:part>.5?base+1:std::fmod(base,2)==0?base:base+1;
}
DrawQuad rectangle(std::shared_ptr<const Image> image,double x,double y,double w,double h,
                   double u1=1,double v1=1,unsigned alpha=255) {
    DrawQuad q;q.image=std::move(image);
    for(unsigned n=0;n<4;++n) {
        const bool right=n==1||n==2,bottom=n>=2;
        auto& v=q.vertices[n];v.x=static_cast<float>(x+(right?w:0));v.y=static_cast<float>(y+(bottom?h:0));
        v.u=static_cast<float>(right?u1:0);v.v=static_cast<float>(bottom?v1:0);
        v.color={255,255,255,static_cast<std::uint8_t>(alpha)};
    }
    return q;
}
std::shared_ptr<const Image> backing() {
    static auto im=std::make_shared<const Image>(Image{1,1,{16,24,40,240}});return im;
}
}
int GameplayHud::number(const IniFile& ini,const std::string& section,const std::string& key) const {
    const auto n=ini.integer(section,key);
    if(!n||*n < -800||*n>1600)throw std::runtime_error("HUD missing/out-of-range "+section+"."+key);
    return *n;
}
const Image& GameplayHud::image(const std::string& key) const {return *images_.at(key);}
GameplayHud::GameplayHud(const AssetSource& source) {
    const auto db=read_dtm(source.read("data/Resources.dtm"));ResourceStore store(source,db);
    const auto manifest=read_manifest(source.read("data/data.xml"));
    general_=load_bitmap_font(source,manifest,"FONT_GENERAL");text_=load_bitmap_font(source,manifest,"FONT_TUTORIAL");
    stage_=load_bitmap_font(source,manifest,"FONT_STAGE_NAME");
    hud_=read_ini(source.read("data/game_menu.ini"));
    tutorial_=read_ini(source.read("data/tutorial/tutorial.ini"));
    for(const auto& binding:std::vector<std::pair<std::string,std::string>>{
        {"scores","icon_image"},{"life","icon_image"},{"level","icon_image"},
        {"hit","image"},{"oxygen","back_image"},{"oxygen","bar_image"},{"star","plate"},
        {"condition","item_plate"},{"condition","time_plate"},{"bonus","plate_image"}}) {
        const auto key=hud_.get(binding.first,binding.second);
        if(!key)throw std::runtime_error("Missing HUD image binding");
        images_[key->bytes]=store.image(key->bytes);
    }
    const auto bonus_ini=read_ini(source.read("data/objects/bonus/bonus.ini"));
    static constexpr const char* kPowerupSecs[4]={"freeze","sleep","lava_boots","ice_boots"};
    for(std::size_t i=0;i<4;++i) {
        if(const auto p=bonus_ini.get(kPowerupSecs[i],"name")) {
            auto path=p->bytes;
            while(!path.empty()&&(path.back()==' '||path.back()=='\t'))path.pop_back();
            powerup_icons_[i]=load_map_image(source,path).image;
        }
    }
    const auto plate=tutorial_.get("main","plate_image");
    if(!plate)throw std::runtime_error("Missing tutorial plate");
    images_[plate->bytes]=store.image(plate->bytes);
    for(const auto* key:{"tu_money","tu_turtle","tu_exit","tu_water","tu_checkpoint","tu_water_jump","tu_hit","tu_star"})
        tutorial_images_[key]=load_map_image(source,std::string("data/tutorial/")+key+".jpg").image;
    for(const auto* section:{"scores","life","level"}) {
        for(const auto* field:{"icon_x","icon_y","text_x","text_y"})number(hud_,section,field);
        if(field(hud_,section,"text_font")!="FONT_GENERAL")throw std::runtime_error("Unsupported HUD font");
    }
    for(const auto* field:{"plate_x","plate_y","text_x","text_y","text_size_x","text_size_y"})number(tutorial_,"main",field);
    if(field(tutorial_,"main","font")!="FONT_TUTORIAL")throw std::runtime_error("Unsupported tutorial font");
}
HudFrame GameplayHud::frame(const HudState& s) const {
    if(!std::isfinite(s.health)||!std::isfinite(s.air)||!std::isfinite(s.maximum_air)||s.maximum_air<=0)
        throw std::runtime_error("Invalid HUD vitals");
    HudFrame out;
    auto label=[&](std::string role,std::string content,const BitmapFont& font,double x,double baseline,
                   double max_width=0,std::optional<TextClip> clip=TextClip{},unsigned alpha=255) {
        TextStyle st;st.x=x;st.y=baseline-font.ascent();st.max_width=max_width;st.clip=clip;
        if(role=="tutorial")st.line_step=20;
        st.color={255,255,255,static_cast<std::uint8_t>(alpha)};
        auto text=layout_text(font,content,st);out.missing_glyphs+=text.missing_glyphs;
        out.labels.push_back({std::move(role),std::move(content),x,baseline});
        out.quads.insert(out.quads.end(),text.quads.begin(),text.quads.end());
    };
    auto sprite=[&](const IniFile& ini,const std::string& section,const std::string& key,const std::string& prefix,unsigned alpha=255) {
        const auto name=field(ini,section,key);const auto& im=image(name);
        out.quads.push_back(rectangle(images_.at(name),number(ini,section,prefix+"x"),number(ini,section,prefix+"y"),im.width,im.height,1,1,alpha));
    };
    sprite(hud_,"scores","icon_image","icon_");
    sprite(hud_,"life","icon_image","icon_");
    sprite(hud_,"level","icon_image","icon_");
    std::ostringstream score;score<<std::setw(7)<<std::setfill('0')<<s.score;
    label("score",score.str(),general_,number(hud_,"scores","text_x"),number(hud_,"scores","text_y"));
    label("lives","x "+std::to_string(s.lives),general_,number(hud_,"life","text_x"),number(hud_,"life","text_y"));
    const auto level=std::to_string(s.world)+"-"+std::to_string(s.level);
    label("level",level,general_,number(hud_,"level","text_x")-1-measure_text(general_,level),number(hud_,"level","text_y"));
    // 0x47a440 / 0x478a90: bonus [condition] mode replaces [star] plate with time + item counter.
    if(s.collection_goal_mode) {
        sprite(hud_,"condition","time_plate","time_plate_");
        sprite(hud_,"condition","item_plate","item_plate_");
        const unsigned secs=(s.bonus_ticks_remaining+99U)/100U;
        std::ostringstream tstr;
        tstr<<(secs/60U)<<':'<<std::setw(2)<<std::setfill('0')<<(secs%60U);
        const auto ttxt=tstr.str();
        label("bonus_time",ttxt,general_,number(hud_,"condition","time_x")-measure_text(general_,ttxt)*0.5,
              number(hud_,"condition","time_y"));
        const auto ctxt=std::to_string(s.collected)+"/"+std::to_string(s.total_goal_coins);
        label("bonus_items",ctxt,general_,number(hud_,"condition","item_x")-measure_text(general_,ctxt)*0.5,
              number(hud_,"condition","item_y"));
    } else {
        sprite(hud_,"star","plate","plate_");
        const auto stars=std::to_string(s.stars);
        label("stars",stars,general_,number(hud_,"star","text_x")-measure_text(general_,stars),number(hud_,"star","text_y"));
    }
    // 0x47ddc0: active timed powerup indicators stacked vertically from [bonus] layout.
    const std::array<unsigned,4> timers{s.freeze_ms,s.sleep_ms,s.lava_boots_ms,s.ice_boots_ms};
    const int bx=number(hud_,"bonus","x"),by=number(hud_,"bonus","y"),bstep=number(hud_,"bonus","step");
    const int bpx=number(hud_,"bonus","plate_x"),bpy=number(hud_,"bonus","plate_y");
    const int bfx=number(hud_,"bonus","font_x"),bfy=number(hud_,"bonus","font_y");
    const int bix=number(hud_,"bonus","icon_x"),biy=number(hud_,"bonus","icon_y");
    const int bisx=number(hud_,"bonus","icon_sx"),bisy=number(hud_,"bonus","icon_sy");
    const auto bplate_key=field(hud_,"bonus","plate_image");
    const auto& bplate_im=image(bplate_key);
    unsigned active_slot=0;
    for(std::size_t i=0;i<4;++i) {
        if(timers[i]==0)continue;
        // 0x47ddc0: blink every 80 ms during final 1000 ms.
        const unsigned alpha=(timers[i]<1000U&&((timers[i]/80U)&1U)!=0U)?0U:255U;
        const int sy=by+static_cast<int>(active_slot)*bstep;
        ++active_slot;
        if(alpha==0U)continue;
        out.quads.push_back(rectangle(images_.at(bplate_key),bx+bpx,sy+bpy,bplate_im.width,bplate_im.height,1,1,alpha));
        if(powerup_icons_[i]) {
            // Bonus icons are 10-frame horizontal strips; draw frame 0 (u1=0.1).
            out.quads.push_back(rectangle(powerup_icons_[i],bx+bix,sy+biy,bisx,bisy,0.1,1.0,alpha));
        }
        const unsigned sec=timers[i]/1000U;
        std::ostringstream pstr;
        pstr<<(sec/60U)<<':'<<std::setw(2)<<std::setfill('0')<<(sec%60U);
        label("powerup",pstr.str(),stage_,bx+bfx,sy+bfy,0,TextClip{},alpha);
    }
    const auto heart=field(hud_,"hit","image");const auto& hi=image(heart);
    const double health=std::clamp(double(s.health),0.,64.);
    const auto whole=static_cast<unsigned>(std::floor(health));
    const double step=hi.width+hud_.integer("hit","space").value_or(0);
    for(unsigned n=0;n<whole;++n)out.quads.push_back(rectangle(images_.at(heart),number(hud_,"hit","x")+n*step,number(hud_,"hit","y"),hi.width,hi.height));
    const double part=nearest_even((health-whole)*hi.width);
    if(part>0)out.quads.push_back(rectangle(images_.at(heart),number(hud_,"hit","x")+whole*step,number(hud_,"hit","y"),part,hi.height,part/hi.width));
    if(s.oxygen_ticks) {
        const unsigned alpha=std::min(s.oxygen_ticks,20U)*255/20;
        sprite(hud_,"oxygen","back_image","back_",alpha);
        const auto bar=field(hud_,"oxygen","bar_image");const auto& im=image(bar);
        const auto width=nearest_even(im.width*std::clamp(double(s.air)/s.maximum_air,0.,1.));
        if(s.air>.001f&&width>0)out.quads.push_back(rectangle(images_.at(bar),number(hud_,"oxygen","bar_x"),number(hud_,"oxygen","bar_y"),width,im.height,width/im.width,1,alpha));
    }
    if(s.prompt&&s.prompt_ticks&&s.phase==SessionPhase::Playing) {
        const unsigned alpha=std::min(s.prompt_ticks,30U)*255/30;
        sprite(tutorial_,"main","plate_image","plate_",alpha);
        const auto portrait=tutorial_images_.find(s.prompt->key);
        if(portrait!=tutorial_images_.end()) {
            const auto& im=*portrait->second;
            const double cx=number(tutorial_,"main","plate_x")+number(tutorial_,"main","image_x");
            const double cy=number(tutorial_,"main","plate_y")+number(tutorial_,"main","image_y");
            out.quads.push_back(rectangle(portrait->second,cx-im.width/2,cy-im.height/2,im.width,im.height,1,1,alpha));
        }
        const double x=number(tutorial_,"main","plate_x")+number(tutorial_,"main","text_x");
        const double y=number(tutorial_,"main","plate_y")+number(tutorial_,"main","text_y");
        const double w=number(tutorial_,"main","text_size_x"),h=number(tutorial_,"main","text_size_y");
        const auto prompt_text=localized_dtm_string(s.language,s.prompt->key,s.prompt->text);
        TextStyle st;st.max_width=w;st.line_step=20;const auto measured=layout_text(text_,prompt_text,st);
        // The tutorial consumer uses an explicit20px line step (0x488750).
        // 0x4d43a0/0x4d4740: first baseline uses ascent-padding; measured
        // height returns final baseline offset + descent - line step.
        const double height=measured.lines?text_.line_height()-text_.ascent_padding()+(measured.lines-1)*20.:0;
        const double baseline=y+std::trunc((h-height)/2)+text_.ascent()-text_.ascent_padding();
        label("tutorial",prompt_text,text_,x,baseline,w,TextClip{x,y,w,h},alpha);
        out.quads.push_back(rectangle(backing(),180,45,610,32));
        label("controls",ui_text(s.language,UiText::HudControlsBar),text_,188,68,594,TextClip{188,47,594,27});
    }
    std::string status;
    switch(s.phase) {
    case SessionPhase::AwaitingRetry:status=ui_text(s.language,UiText::HudRetryStatus);break;
    case SessionPhase::GameOver:status=ui_text(s.language,UiText::HudGameOverStatus);break;
    case SessionPhase::Completed:status=ui_text(s.language,UiText::HudCompletedStatus);break;
    default:break;
    }
    if(!status.empty()) {
        out.quads.push_back(rectangle(backing(),80,258,640,84));
        label("status",status,text_,100,294,600,TextClip{100,270,600,60});
    }
    return out;
}
HudState hud_state(const LevelSession& session,unsigned oxygen_ticks,unsigned world,unsigned level) {
    const auto& s=session.state();HudState h;h.score=s.score;h.stars=s.stars;h.lives=s.lives;
    h.health=s.health;h.air=s.air;h.maximum_air=s.maximum_air;h.phase=s.phase;
    h.oxygen_ticks=oxygen_ticks;h.world=world;h.level=level;
    h.prompt=session.guidance().prompt();h.prompt_ticks=session.guidance().prompt_ticks();
    h.collection_goal_mode=session.collection_goal_mode();
    h.collected=s.collected;h.total_goal_coins=session.total_goal_coins();
    h.bonus_ticks_remaining=session.bonus_ticks_remaining();
    h.freeze_ms=s.freeze_ms;h.sleep_ms=s.sleep_ms;
    h.lava_boots_ms=s.lava_boots_ms;h.ice_boots_ms=s.ice_boots_ms;
    return h;
}
unsigned advance_oxygen_fade(unsigned ticks,bool swimming) {
    ticks=std::min(ticks,20U);
    return swimming?std::min(ticks+1,20U):ticks?ticks-1:0;
}
} // namespace ag
