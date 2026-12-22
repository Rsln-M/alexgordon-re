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
    const auto lang=flow.active_language();
    std::vector<DrawQuad> out;
    if(flow.screen()==FlowScreen::Main)out.push_back(rect(background_,0,0,800,600));
    if(!flow.playing()) {
        out.push_back(rect(solid_,0,0,800,600,{10,18,30,210}));
        if(flow.screen()==FlowScreen::Overworld||flow.screen()==FlowScreen::Shop)
            out.push_back(rect(solid_,60,95,680,415,{16,30,50,245}));
        else
            out.push_back(rect(solid_,185,120,430,398,{16,30,50,245}));
    }
    auto text=[&](const char* content,double y,double available,std::array<std::uint8_t,4> color) {
        TextStyle style;style.scale=std::min(1.0,available/std::max(1.0,measure_text(font_,content)));
        style.x=(800-measure_text(font_,content)*style.scale)/2;style.y=y;style.color=color;
        auto t=layout_text(font_,content,style);out.insert(out.end(),t.quads.begin(),t.quads.end());
    };
    if(flow.playing()) {
        // Authored mnGame plate; crop/hit region constrained to 800px canvas.
        out.push_back(rect(pause_,686,0,114,57));
        const char* menu_lbl=ui_text(lang,UiText::MenuButton);
        TextStyle st;st.x=710;st.y=16;st.scale=std::min(1.0,82/std::max(1.0,measure_text(font_,menu_lbl)));
        auto label=layout_text(font_,menu_lbl,st);out.insert(out.end(),label.quads.begin(),label.quads.end());
        return out;
    }
    const double title_y=(flow.screen()==FlowScreen::Overworld||flow.screen()==FlowScreen::Shop)?106.0:142.0;
    text(flow.title(),title_y,390,{255,230,130,255});
    if(flow.screen()==FlowScreen::Overworld) {
        const std::uint32_t stars=flow.progress()?flow.progress()->total_stars:0;
        const std::string sub=std::string(ui_text(lang,UiText::WorldLabel))+std::to_string(flow.overworld_world())+
            "   "+ui_text(lang,UiText::StarsLabel)+std::to_string(stars);
        text(sub.c_str(),130,620,{220,235,255,255});
    } else if(flow.screen()==FlowScreen::Shop) {
        const std::uint32_t coins=flow.shop()?flow.shop()->coins:0;
        const std::string sub=std::string(ui_text(lang,UiText::ShopCoinsLabel))+std::to_string(coins);
        text(sub.c_str(),155,540,{220,255,220,255});
    } else if(flow.screen()==FlowScreen::Completed&&!flow.level_summary().level_id.empty()) {
        const auto& s=flow.level_summary();
        const std::string l1=std::string(ui_text(lang,UiText::TallyScore))+std::to_string(s.score);
        const std::string l2=std::string(ui_text(lang,UiText::TallyCoins))+std::to_string(s.collected)+"/"+std::to_string(s.total_coins);
        const std::string l3=std::string(ui_text(lang,UiText::TallyStars))+std::to_string(s.stars)+"   "+
            ui_text(lang,UiText::TallySecrets)+std::to_string(s.secrets);
        text(l1.c_str(),190,390,{230,240,255,255});
        text(l2.c_str(),220,390,{230,240,255,255});
        text(l3.c_str(),250,390,{230,240,255,255});
        if(s.bonus)text(ui_text(lang,UiText::TallyBonusClear),280,390,{255,230,130,255});
    } else if(flow.screen()==FlowScreen::Controls) {
        text(ui_text(lang,UiText::ControlsLine1),200,390,{235,240,250,255});
        text(ui_text(lang,UiText::ControlsLine2),245,390,{235,240,250,255});
        text(ui_text(lang,UiText::ControlsLine3),290,390,{235,240,250,255});
        text(ui_text(lang,UiText::ControlsLine4),335,390,{235,240,250,255});
    } else if(flow.screen()==FlowScreen::Credits) {
        text(ui_text(lang,UiText::CreditsLine1),215,390,{255,230,130,255});
        text(ui_text(lang,UiText::CreditsLine2),265,390,{235,240,250,255});
        text(ui_text(lang,UiText::CreditsLine3),315,390,{210,220,235,255});
    } else if(flow.screen()==FlowScreen::Ending) {
        const std::string key="final"+std::to_string(flow.ending_slide());
        const char* ru_fallback[]={
            "И где мой амулет?",
            "Он со мной. А где моя сестра?",
            "Я покажу ее тебе только когда ты покажешь мне амулет!",
            "Вот он, на своем месте. Отпусти мою сестру.",
            "Я выполнил свое обещание! Но...",
            "Я не могу к нему прикоснуться...",
            "Тут я уже не буду ничем тебе помогать."
        };
        const auto line=localized_dtm_string(lang,key,ru_fallback[std::min(flow.ending_slide(),6u)]);
        TextStyle st;st.x=210;st.y=235;st.max_width=380;st.line_step=24;st.color={255,245,220,255};
        auto t=layout_text(font_,line,st);out.insert(out.end(),t.quads.begin(),t.quads.end());
    }
    const auto buttons=flow.buttons();
    for(unsigned i=0;i<buttons.size();++i) {
        const auto& b=buttons[i];const bool selected=i==flow.selection();
        out.push_back(rect(solid_,b.x,b.y,b.w,b.h,selected?
            std::array<std::uint8_t,4>{80,110,150,255}:std::array<std::uint8_t,4>{35,52,78,255}));
        const double avail=b.w-16;
        TextStyle style;style.scale=std::min(1.0,avail/std::max(1.0,measure_text(font_,b.label)));
        style.x=b.x+(b.w-measure_text(font_,b.label)*style.scale)/2;
        style.y=b.y+(b.h-font_.line_height()*style.scale)/2;
        style.color={255,255,255,255};
        auto t=layout_text(font_,b.label,style);out.insert(out.end(),t.quads.begin(),t.quads.end());
    }
    if(!flow.notice().empty())text(flow.notice().c_str(),522,740,{255,230,130,255});
    else if(flow.screen()==FlowScreen::Settings&&!flow.audio_available())text(ui_text(lang,UiText::AudioUnavailable),522,740,{255,230,130,255});
    else if(flow.screen()==FlowScreen::Paused)
        text(ui_text(lang,UiText::PauseSaveHint),522,740,{230,230,230,255});
    text(ui_text(lang,flow.screen()==FlowScreen::Settings?UiText::SettingsNavHint:UiText::MenuNavHint),548,740,{230,230,230,255});
    if(flow.screen()==FlowScreen::Main)
        text(ui_text(lang,UiText::MainControlsHint),572,740,{230,230,230,255});
    return out;
}
} // namespace ag
