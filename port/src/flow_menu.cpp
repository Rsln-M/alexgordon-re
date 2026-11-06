#include "alexgordon/flow_menu.hpp"
#include <algorithm>
namespace ag {
namespace {
DrawQuad rect(std::shared_ptr<const Image> image,double x,double y,double w,double h,
              std::array<std::uint8_t,4> tint={255,255,255,255}) {
    DrawQuad q;q.image=std::move(image);
    for(unsigned i=0;i<4;++i) {
        const bool right=i==1||i==2,bottom=i>=2;
        q.vertices[i]={static_cast<float>(x+(right?w:0)),static_cast<float>(y+(bottom?h:0)),
            right?1.f:0.f,bottom?1.f:0.f,tint};
    }
    return q;
}
}
FlowMenu::FlowMenu(const AssetSource& assets) {
    font_=load_bitmap_font(assets,read_manifest(assets.read("data/data.xml")),"FONT_TUTORIAL");
    background_=std::make_shared<const Image>(load_image(assets,"data/images/menu/loading_back.jpg"));
    const auto db=read_dtm(assets.read("data/Resources.dtm"));ResourceStore store(assets,db);
    pause_=store.image("menu_botton");
    solid_=std::make_shared<const Image>(Image{1,1,{255,255,255,255}});
}
std::vector<DrawQuad> FlowMenu::frame(const PlayerFlow& flow) const {
    std::vector<DrawQuad> out;
    if(flow.screen()==FlowScreen::Main)out.push_back(rect(background_,0,0,800,600));
    if(!flow.playing()) {
        out.push_back(rect(solid_,0,0,800,600,{10,18,30,210}));
        out.push_back(rect(solid_,185,135,430,375,{16,30,50,245}));
    }
    auto text=[&](const char* content,double y,double available,std::array<std::uint8_t,4> color) {
        TextStyle style;style.scale=std::min(1.0,available/std::max(1.0,measure_text(font_,content)));
        style.x=(800-measure_text(font_,content)*style.scale)/2;style.y=y;style.color=color;
        auto t=layout_text(font_,content,style);out.insert(out.end(),t.quads.begin(),t.quads.end());
    };
    if(flow.playing()) {
        // Authored mnGame plate; crop/hit region constrained to800px canvas.
        out.push_back(rect(pause_,686,0,114,57));
        TextStyle st;st.x=710;st.y=16;st.scale=std::min(1.0,82/std::max(1.0,measure_text(font_,"Меню")));
        auto label=layout_text(font_,"Меню",st);out.insert(out.end(),label.quads.begin(),label.quads.end());
        return out;
    }
    text(flow.title(),165,390,{255,230,130,255});
    const auto buttons=flow.buttons();
    for(unsigned i=0;i<buttons.size();++i) {
        const auto& b=buttons[i];const bool selected=i==flow.selection();
        out.push_back(rect(solid_,b.x,b.y,b.w,b.h,selected?
            std::array<std::uint8_t,4>{80,110,150,255}:std::array<std::uint8_t,4>{35,52,78,255}));
        text(b.label.c_str(),b.y+(b.h-font_.line_height())/2,b.w-20,{255,255,255,255});
    }
    if(!flow.notice().empty())text(flow.notice().c_str(),510,740,{255,230,130,255});
    else if(flow.screen()==FlowScreen::Settings&&!flow.audio_available())text("Звук недоступен.",510,740,{255,230,130,255});
    else if(flow.screen()==FlowScreen::Paused)
        text("Сохранение: контрольная точка. Временные предметы сбрасываются.",510,740,{230,230,230,255});
    text(flow.screen()==FlowScreen::Settings?"Вверх/вниз: выбор   Влево/вправо: громкость   Esc: отмена":
        "Стрелки: выбор   Enter: принять   Esc: назад",540,740,{230,230,230,255});
    if(flow.screen()==FlowScreen::Main)
        text("Движение: A/D   Прыжок: пробел   Пауза: Esc",570,740,{230,230,230,255});
    return out;
}
} // namespace ag
