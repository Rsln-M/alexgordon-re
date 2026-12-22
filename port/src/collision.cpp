#include "alexgordon/collision.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace ag {
namespace {
CollisionVec add(CollisionVec a,CollisionVec b) { return {a.x+b.x,a.y+b.y}; }
CollisionVec sub(CollisionVec a,CollisionVec b) { return {a.x-b.x,a.y-b.y}; }
CollisionVec mul(CollisionVec a,float b) { return {a.x*b,a.y*b}; }
float dot(CollisionVec a,CollisionVec b) { return a.x*b.x+a.y*b.y; }
bool finite(CollisionVec v) { return std::isfinite(v.x)&&std::isfinite(v.y); }
using Quad=std::array<CollisionVec,4>;
Quad rectangle(CollisionBounds b,bool feet) {
    const float bottom=b.y+b.height, top=feet?bottom-8.0f:b.y;
    return {{{b.x,top},{b.x,bottom},{b.x+b.width,bottom},{b.x+b.width,top}}};
}
struct Axis { CollisionVec vector; float value=0; };
// Interval projection and per-axis time rule recovered at 0x438f70/0x439130.
// This intentionally retains the original independent axis acceptance rule.
bool axis_test(const Quad& q,CollisionVec line,CollisionVec offset,
               CollisionVec velocity,Axis& axis) {
    float low=dot(q[0],axis.vector),high=low;
    for(std::size_t i=1;i<q.size();++i) {
        const float p=dot(q[i],axis.vector);low=std::min(low,p);high=std::max(high,p);
    }
    const float endpoint=dot(line,axis.vector), origin=dot(offset,axis.vector);
    const float a=origin+low-std::max(0.0f,endpoint);
    const float b=std::min(0.0f,endpoint)-(origin+high);
    if(a<=0 && b<=0) { axis.value=std::max(a,b);return true; }
    const float speed=dot(axis.vector,velocity);
    if(std::abs(speed)<1e-7f)return false;
    float t0=-a/speed,t1=b/speed;
    if(t1<t0)std::swap(t0,t1);
    axis.value=t0>0?t0:t1;
    return axis.value>=0 && axis.value<=1;
}
// 0x4392c0 chooses the greatest positive axis time; otherwise greatest normalized
// penetration. Equal penetration favors an axis with both components nonzero.
bool choose(std::vector<Axis>& axes,CollisionVec& normal,float& time) {
    int selected=-1;time=0;
    for(std::size_t i=0;i<axes.size();++i) {
        if(axes[i].value>0 && axes[i].value>time) {
            selected=static_cast<int>(i);time=axes[i].value;
        }
    }
    if(selected!=-1) {
        normal=axes[static_cast<std::size_t>(selected)].vector;
        const float length=std::sqrt(dot(normal,normal));
        if(length==0)return false;
        normal=mul(normal,1.0f/length);return true;
    }
    for(auto& axis:axes) {
        const float length=std::sqrt(dot(axis.vector,axis.vector));
        if(length>0) {axis.vector=mul(axis.vector,1.0f/length);axis.value/=length;}
        if(selected==-1 || axis.value>time ||
           (axis.value==time && axis.vector.x!=0 && axis.vector.y!=0)) {
            normal=axis.vector;time=axis.value;selected=1;
        }
    }
    return selected!=-1 && dot(normal,normal)>0;
}
bool contact(const CollisionSegment& segment,CollisionVec position,CollisionVec velocity,
             CollisionBounds bounds,std::uint16_t mask,CollisionContact& out) {
    const bool solid=(segment.flags&1)!=0;
    if((segment.flags&0x10)!=0 || (mask&(solid?0x20:0x40))==0)return false;
    if(!solid && velocity.y<=-0.0001f)return false; // 0x439921
    const float left=position.x+bounds.x+std::min(0.0f,velocity.x);
    const float right=position.x+bounds.x+bounds.width+std::max(0.0f,velocity.x);
    const float top=position.y+bounds.y+std::min(0.0f,velocity.y);
    const float bottom=position.y+bounds.y+bounds.height+std::max(0.0f,velocity.y);
    if(right<=std::min(segment.a.x,segment.b.x) || std::max(segment.a.x,segment.b.x)<=left ||
       bottom<=std::min(segment.a.y,segment.b.y) || std::max(segment.a.y,segment.b.y)<=top)return false;
    const Quad q=rectangle(bounds,!solid);
    const CollisionVec line=sub(segment.b,segment.a), offset=sub(position,segment.a);
    std::vector<Axis> axes;
    if(solid) {
        for(std::size_t i=0;i<q.size();++i) {
            const auto d=sub(q[i],q[(i+3)%4]);axes.push_back({{-d.y,d.x},0});
        }
        axes.push_back({{line.y,-line.x},0});
        axes.push_back({{-line.y,line.x},0});
        axes.push_back({line,0});
    } else {
        const auto edge=sub(q[1],q[0]);
        axes={{{edge.x,edge.y},0},{{-edge.y,edge.x},0},
              {{line.x,line.y},0},{{-line.y,line.x},0}};
    }
    for(auto& axis:axes)if(!axis_test(q,line,offset,velocity,axis))return false;
    if(!choose(axes,out.normal,out.time))return false;
    if(solid) {
        const CollisionVec center{bounds.x+bounds.width*.5f,bounds.y+bounds.height*.5f};
        if(dot(add(offset,sub(center,mul(line,.5f))),out.normal)<0)out.normal=mul(out.normal,-1);
    } else if(dot(out.normal,{line.y,-line.x})<0)out.normal=mul(out.normal,-1);
    out.flags=segment.flags;out.segment=segment.source_index;return true;
}
void validate(const std::vector<CollisionSegment>& segments) {
    for(const auto& s:segments) {
        if(!finite(s.a)||!finite(s.b)||!std::isfinite(s.extra))
            throw std::runtime_error("Nonfinite WRF collision segment");
        // Reject degenerate geometry explicitly as portable policy.
        if(s.a.x==s.b.x && s.a.y==s.b.y)throw std::runtime_error("Degenerate WRF collision segment");
    }
}
}
CollisionWorld::CollisionWorld(const WrfFile& wrf) {
    segments_.reserve(wrf.records.size());
    initial_flags_.reserve(wrf.records.size());
    for(std::size_t i=0;i<wrf.records.size();++i) {
        const auto& r=wrf.records[i];
        segments_.push_back({{r.values[0],r.values[1]},{r.values[2],r.values[3]},r.values[4],r.flag,i});
        initial_flags_.push_back(r.flag);
    }
    validate(segments_);
}
CollisionWorld::CollisionWorld(std::vector<CollisionSegment> segments):segments_(std::move(segments)) {
    initial_flags_.reserve(segments_.size());
    for(std::size_t i=0;i<segments_.size();++i) {
        segments_[i].source_index=i;
        initial_flags_.push_back(segments_[i].flags);
    }
    validate(segments_);
}
std::size_t CollisionWorld::disable_segments_in_bounds(CollisionBounds box, float margin) {
    const float x0=box.x-margin,y0=box.y-margin;
    const float x1=box.x+box.width+margin,y1=box.y+box.height+margin;
    std::size_t disabled=0;
    for(auto& s:segments_) {
        if((s.flags&0x10u)!=0)continue;
        const bool a_in=s.a.x>=x0&&s.a.x<=x1&&s.a.y>=y0&&s.a.y<=y1;
        const bool b_in=s.b.x>=x0&&s.b.x<=x1&&s.b.y>=y0&&s.b.y<=y1;
        if(a_in&&b_in) {
            s.flags=static_cast<std::uint8_t>(s.flags|0x10u);
            ++disabled;
        }
    }
    return disabled;
}
void CollisionWorld::reset_segment_flags() {
    for(std::size_t i=0;i<segments_.size()&&i<initial_flags_.size();++i) {
        segments_[i].flags=initial_flags_[i];
    }
}
std::optional<CollisionContact> CollisionWorld::sweep_line(CollisionVec a,CollisionVec b,
        CollisionVec velocity,std::uint16_t mask,bool solid_only) const {
    if(!finite(a)||!finite(b)||!finite(velocity))throw std::runtime_error("Invalid swept line query");
    std::optional<CollisionContact> best;
    const auto edge=sub(b,a);
    const Quad points{{{0,0},{0,0},edge,edge}};
    for(const auto& s:segments_) {
        const bool solid=(s.flags&1)!=0;
        if((s.flags&0x10) || !(mask&(solid?0x20:0x40)) ||
           (!solid && (solid_only || velocity.y<=-.0001f)))continue;
        const float left=std::min(a.x,b.x)+std::min(0.f,velocity.x);
        const float right=std::max(a.x,b.x)+std::max(0.f,velocity.x);
        const float top=std::min(a.y,b.y)+std::min(0.f,velocity.y);
        const float bottom=std::max(a.y,b.y)+std::max(0.f,velocity.y);
        if(std::min(s.a.x,s.b.x)>right || std::max(s.a.x,s.b.x)<left ||
           std::min(s.a.y,s.b.y)>bottom || std::max(s.a.y,s.b.y)<top)continue;
        const auto line=sub(s.b,s.a);
        std::vector<Axis> axes{{edge,0},{{-edge.y,edge.x},0},
            {line,0},{{-line.y,line.x},0}};
        bool accepted=true;
        for(auto& axis:axes)if(!axis_test(points,line,sub(a,s.a),velocity,axis)){accepted=false;break;}
        CollisionContact c;
        if(!accepted || !choose(axes,c.normal,c.time))continue;
        if(dot(c.normal,{line.y,-line.x})<0)c.normal=mul(c.normal,-1);
        if(dot(velocity,c.normal)>=0 || (best && best->time<=c.time))continue;
        c.flags=s.flags;c.segment=s.source_index;best=c;
    }
    return best;
}
CollisionResult CollisionWorld::solve(CollisionVec position,CollisionVec velocity,
        CollisionBounds bounds,std::uint16_t mask,float restitution,float friction,double restitution_decay) const {
    if(!finite(position)||!finite(velocity)||!finite({bounds.x,bounds.y})||
       !finite({bounds.width,bounds.height})||bounds.width<=0||bounds.height<=0||
       !std::isfinite(restitution)||!std::isfinite(friction)||!std::isfinite(restitution_decay)||
       restitution_decay<0||restitution_decay>1)
        throw std::runtime_error("Invalid collision query");
    CollisionResult result;result.position=position;result.velocity=velocity;
    // Deterministic file-order scan replaces the original spatial hash. Contact
    // ordering at equal times is therefore provisional; see evidence report.
    // The retained prefix, segment deduplication and 64-record capacity follow
    // 0x439960 / 0x43ac00 / 0x43ac90, rather than repeatedly resolving one edge.
    std::vector<CollisionContact> candidates;
    auto collect=[&] {
        for(const auto& segment:segments_) {
            if(std::any_of(candidates.begin(),candidates.end(),[&](const auto& c){return c.segment==segment.source_index;}))continue;
            CollisionContact c;
            if(!contact(segment,result.position,result.velocity,bounds,mask,c))continue;
            if(candidates.size()==64){result.iteration_limit=true;continue;}
            const auto at=std::find_if(candidates.begin(),candidates.end(),[&](const auto& old){return c.time<old.time;});
            candidates.insert(at,c);
        }
    };
    collect();
    std::size_t index=0;
    while(index<candidates.size()) {
        const auto c=candidates[index];
        const float inward=dot(result.velocity,c.normal);
        if(c.time<0)result.position=add(result.position,mul(c.normal,-c.time));
        if(inward<0) {
            if(c.time>0)result.position=add(result.position,mul(result.velocity,c.time));
            const auto normal=mul(c.normal,inward),tangent=sub(result.velocity,normal);
            result.velocity=sub(mul(tangent,1-friction),mul(normal,restitution));
        }
        result.grounded=result.grounded || c.normal.y<-.2f;
        result.contacts.push_back(c);
        restitution=static_cast<float>(restitution*restitution_decay);
        candidates.resize(index+1);
        ++index;collect();
    }
    return result;
}
} // namespace ag
