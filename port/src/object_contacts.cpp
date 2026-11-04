#include "alexgordon/object_contacts.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <set>
#include <stdexcept>

namespace ag {
namespace {
using Quad=std::array<CollisionVec,4>;
struct Axis {CollisionVec normal;float value=0;};
float dot(CollisionVec a,CollisionVec b){return a.x*b.x+a.y*b.y;}
CollisionVec sub(CollisionVec a,CollisionVec b){return {a.x-b.x,a.y-b.y};}
bool finite(CollisionVec v){return std::isfinite(v.x)&&std::isfinite(v.y);}
void finite_arithmetic(float value){
    if(!std::isfinite(value))throw std::runtime_error("Object contact arithmetic overflow");
}
Quad rectangle(CollisionBounds b){
    const Quad q{{{b.x,b.y},{b.x,b.y+b.height},
        {b.x+b.width,b.y+b.height},{b.x+b.width,b.y}}};
    for(const auto& p:q)if(!finite(p))throw std::runtime_error("Object contact arithmetic overflow");
    return q;
}
std::array<float,2> project(const Quad& q,CollisionVec axis){
    std::array<float,2> r{dot(q[0],axis),dot(q[0],axis)};
    finite_arithmetic(r[0]);
    for(std::size_t i=1;i<q.size();++i){const float p=dot(q[i],axis);finite_arithmetic(p);
        r[0]=std::min(r[0],p);r[1]=std::max(r[1],p);}return r;
}
// Generalizes the existing B4 segment projection to the two four-point polygons
// used by 0x4389c0. Independent axis acceptance follows 0x439130 exactly.
bool axis_test(const Quad& a,const Quad& b,CollisionVec offset,CollisionVec velocity,Axis& axis){
    const auto p=project(a,axis.normal),q=project(b,axis.normal);
    const float origin=dot(offset,axis.normal);
    const float low=origin+p[0]-q[1],high=q[0]-(origin+p[1]);
    finite_arithmetic(origin);finite_arithmetic(low);finite_arithmetic(high);
    if(low<=0&&high<=0){axis.value=std::max(low,high);return true;}
    const float speed=dot(axis.normal,velocity);
    finite_arithmetic(speed);
    if(std::abs(speed)<1e-7f)return false;
    float t0=-low/speed,t1=high/speed;if(t1<t0)std::swap(t0,t1);
    axis.value=t0>0?t0:t1;return axis.value>=0&&axis.value<=1;
}
bool swept_overlap(const ObjectContactBody& a,const ObjectContactBody& b){
    const float ax=a.position.x+a.bounds.x,ay=a.position.y+a.bounds.y;
    const float bx=b.position.x+b.bounds.x,by=b.position.y+b.bounds.y;
    const std::array<float,8> edges{ax+std::min(0.f,a.velocity.x),
        bx+b.bounds.width+std::max(0.f,b.velocity.x),
        bx+std::min(0.f,b.velocity.x),ax+a.bounds.width+std::max(0.f,a.velocity.x),
        ay+std::min(0.f,a.velocity.y),by+b.bounds.height+std::max(0.f,b.velocity.y),
        by+std::min(0.f,b.velocity.y),ay+a.bounds.height+std::max(0.f,a.velocity.y)};
    for(const auto edge:edges)finite_arithmetic(edge);
    return edges[0]<edges[1]&&edges[2]<edges[3]&&edges[4]<edges[5]&&edges[6]<edges[7];
}
bool time_of_contact(const ObjectContactBody& a,const ObjectContactBody& b,float& time){
    const auto qa=rectangle(a.bounds),qb=rectangle(b.bounds);
    std::array<Axis,8> axes{};
    for(std::size_t i=0;i<4;++i){
        const auto da=sub(qa[i],qa[(i+3)%4]),db=sub(qb[i],qb[(i+3)%4]);
        axes[i].normal={-da.y,da.x};axes[i+4].normal={-db.y,db.x};
    }
    for(auto& axis:axes)if(!axis_test(qa,qb,sub(a.position,b.position),sub(a.velocity,b.velocity),axis))return false;
    // 0x4392c0: greatest positive fraction, otherwise greatest normalized
    // penetration. For these axis-aligned rectangles no diagonal tie applies.
    bool positive=false;time=0;
    for(const auto& axis:axes)if(axis.value>0&&time<axis.value){time=axis.value;positive=true;}
    if(positive)return true;
    bool selected=false;
    for(const auto& axis:axes){
        const float length=std::sqrt(dot(axis.normal,axis.normal));
        finite_arithmetic(length);
        if(length<=0)throw std::runtime_error("Degenerate object contact axis");
        const float value=axis.value/length;
        if(!selected||value>time){selected=true;time=value;}
    }
    return selected;
}
}
std::vector<ObjectContactEvent> query_object_contacts(const std::vector<ObjectContactBody>& bodies){
    std::set<std::size_t> identities;
    for(const auto& b:bodies){
        if(!identities.insert(b.original_index).second)throw std::runtime_error("Duplicate object contact identity");
        if(!finite(b.position)||!finite(b.velocity)||!finite({b.bounds.x,b.bounds.y})||
           !finite({b.bounds.width,b.bounds.height})||b.bounds.width<=0||b.bounds.height<=0)
            throw std::runtime_error("Invalid object contact geometry");
    }
    std::vector<ObjectContactEvent> result;
    for(std::size_t i=0;i<bodies.size();++i){
        const auto& a=bodies[i];std::vector<ObjectContactEvent> queue;
        for(std::size_t j=i+1;j<bodies.size();++j){
            const auto& b=bodies[j];
            if(!((b.enabled&&b.active&&(a.interest&b.category))||
                 (a.enabled&&a.active&&(b.interest&a.category))))continue;
            if(!swept_overlap(a,b))continue;
            if(!a.solid||!b.solid)throw std::runtime_error("One-sided object contact is outside B5c1");
            float time=0;if(!time_of_contact(a,b,time))continue;
            if((a.response&b.category)||(b.response&a.category))
                throw std::runtime_error("Physical object response is outside B5c1");
            // 0x43ac00 keeps the first64 detected records before time insertion.
            // Unique source IDs and one pair scan provide counterpart dedup.
            if(queue.size()==64)continue;
            const ObjectContactEvent event{a.original_index,b.original_index,time};
            const auto at=std::find_if(queue.begin(),queue.end(),[&](const auto& old){return time<old.time;});
            queue.insert(at,event);
        }
        result.insert(result.end(),queue.begin(),queue.end());
    }
    return result;
}
} // namespace ag
