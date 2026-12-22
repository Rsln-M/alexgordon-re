#include "alexgordon/player_flow.hpp"
#include <algorithm>
#include <cmath>

namespace ag {
namespace {
constexpr unsigned kEndingSlides = 7;
UiText shop_category_text(unsigned category) {
    switch(category) {
    case 0:return UiText::ShopCatLand;
    case 1:return UiText::ShopCatHome;
    case 2:return UiText::ShopCatVeranda;
    default:return UiText::ShopCatShip;
    }
}
}
void PlayerFlow::set(FlowScreen s) {
    notice_.clear();screen_=s;selection_=0;barrier_=true;release_=true;clock_.clear();
}
const char* PlayerFlow::title() const {
    const auto lang=active_language();
    switch(screen_) {
    case FlowScreen::Main:return ui_text(lang,UiText::AppTitle);
    case FlowScreen::Paused:return ui_text(lang,UiText::PausedTitle);
    case FlowScreen::Retry:return ui_text(lang,UiText::RetryTitle);
    case FlowScreen::GameOver:return ui_text(lang,UiText::GameOverTitle);
    case FlowScreen::Completed:return ui_text(lang,UiText::CompletedTitle);
    case FlowScreen::Settings:return ui_text(lang,UiText::SettingsTitle);
    case FlowScreen::Overworld:return ui_text(lang,UiText::OverworldTitle);
    case FlowScreen::Shop:return ui_text(lang,UiText::ShopTitle);
    case FlowScreen::Controls:return ui_text(lang,UiText::ControlsTitle);
    case FlowScreen::Credits:return ui_text(lang,UiText::CreditsTitle);
    case FlowScreen::Ending:return ui_text(lang,UiText::EndingTitle);
    case FlowScreen::Confirm:
        return ui_text(lang,pending_==FlowAction::Quit?UiText::ConfirmQuit:
            pending_==FlowAction::Menu?UiText::ConfirmMenu:UiText::ConfirmRestart);
    default:return "";
    }
}
std::vector<FlowButton> PlayerFlow::buttons() const {
    const auto lang=active_language();
    std::vector<FlowButton> out;
    auto add=[&](FlowAction a,std::string label){out.push_back({a,std::move(label),220,210+44.0*out.size(),360,40});};
    switch(screen_) {
    case FlowScreen::Playing:out.push_back({FlowAction::Pause,ui_text(lang,UiText::MenuButton),706,9,94,35});break;
    case FlowScreen::Main:
        if(continue_)add(FlowAction::Continue,ui_text(lang,UiText::ContinueButton));
        add(FlowAction::Start,ui_text(lang,UiText::StartButton));
        if(catalog_) {
            add(FlowAction::Overworld,ui_text(lang,UiText::OverworldButton));
            add(FlowAction::Controls,ui_text(lang,UiText::ControlsButton));
            add(FlowAction::Credits,ui_text(lang,UiText::CreditsButton));
        }
        add(FlowAction::Settings,ui_text(lang,UiText::SettingsButton));
        add(FlowAction::Quit,ui_text(lang,UiText::QuitButton));
        break;
    case FlowScreen::Paused:
        add(FlowAction::Resume,ui_text(lang,UiText::ResumeButton));
        add(FlowAction::Save,ui_text(lang,UiText::SaveButton));
        if(catalog_)add(FlowAction::Overworld,ui_text(lang,UiText::OverworldButton));
        add(FlowAction::Settings,ui_text(lang,UiText::SettingsButton));
        add(FlowAction::Restart,ui_text(lang,UiText::RestartButton));
        add(FlowAction::Menu,ui_text(lang,UiText::MainMenuButton));
        add(FlowAction::Quit,ui_text(lang,UiText::QuitButton));
        break;
    case FlowScreen::Settings:
        add(FlowAction::Fullscreen,ui_text(lang,draft_.fullscreen?UiText::FullscreenOn:UiText::FullscreenOff));
        add(FlowAction::MusicVolume,std::string(ui_text(lang,UiText::MusicPrefix))+std::to_string(draft_.music));
        add(FlowAction::EffectsVolume,std::string(ui_text(lang,UiText::EffectsPrefix))+std::to_string(draft_.effects));
        add(FlowAction::Language,ui_text(lang,draft_.language==Language::English?UiText::LanguageEnglish:UiText::LanguageRussian));
        add(FlowAction::ApplySettings,ui_text(lang,UiText::ApplyButton));
        add(FlowAction::CancelSettings,ui_text(lang,UiText::CancelButton));
        break;
    case FlowScreen::Retry:
        add(FlowAction::Retry,ui_text(lang,UiText::RetryButton));
        add(FlowAction::Menu,ui_text(lang,UiText::MainMenuButton));
        break;
    case FlowScreen::GameOver:
        add(FlowAction::Restart,ui_text(lang,UiText::StartButton));
        add(FlowAction::Menu,ui_text(lang,UiText::MainMenuButton));
        break;
    case FlowScreen::Completed: {
        auto add_c=[&](FlowAction a,std::string label){
            const double start_y=summary_.level_id.empty()?210.0:315.0;
            const double step=summary_.level_id.empty()?44.0:42.0;
            out.push_back({a,std::move(label),220,start_y+step*out.size(),360,36});
        };
        if(final_level_)add_c(FlowAction::Ending,ui_text(lang,UiText::EndingTitle));
        else if(has_next_level_)add_c(FlowAction::NextLevel,ui_text(lang,UiText::NextLevelButton));
        if(catalog_)add_c(FlowAction::Overworld,ui_text(lang,UiText::OverworldButton));
        add_c(FlowAction::Restart,ui_text(lang,UiText::StartButton));
        add_c(FlowAction::Menu,ui_text(lang,UiText::MainMenuButton));
        break;
    }
    case FlowScreen::Confirm:
        add(FlowAction::Cancel,ui_text(lang,UiText::CancelButton));
        add(FlowAction::Accept,ui_text(lang,UiText::AcceptButton));
        break;
    case FlowScreen::Overworld: {
        out.push_back({FlowAction::PrevWorld,ui_text(lang,UiText::PrevWorldButton),90,155,130,34});
        out.push_back({FlowAction::Shop,ui_text(lang,UiText::ShopButton),310,155,180,34});
        out.push_back({FlowAction::NextWorld,ui_text(lang,UiText::NextWorldButton),580,155,130,34});
        if(catalog_) {
            const auto world_levels=levels_in_world(*catalog_,overworld_world_);
            const CampaignProgress empty_progress;
            const auto& prog=progress_?*progress_:empty_progress;
            for(unsigned i=0;i<world_levels.size()&&i<11;++i) {
                const auto* e=world_levels[i];
                const bool unlocked=unlock_all_levels_||is_level_unlocked(*catalog_,prog,e->map_path);
                const bool done=std::find(prog.completed_levels.begin(),prog.completed_levels.end(),e->id)!=prog.completed_levels.end();
                std::string label=e->id+" "+localized_dtm_string(lang,e->name_key,e->russian_name);
                if(done)label+=" ["+std::string(ui_text(lang,UiText::CompletedTag))+"]";
                else if(!unlocked)label+=" ["+std::string(ui_text(lang,UiText::LockedTag))+"]";
                else if(e->bonus)label+=" ["+std::string(ui_text(lang,UiText::BonusTag))+"]";
                const unsigned col=i%2,row=i/2;
                out.push_back({static_cast<FlowAction>(static_cast<unsigned>(FlowAction::SelectLevel0)+i),
                    std::move(label),col==0?90.0:410.0,205.0+row*38.0,300,32});
            }
        }
        out.push_back({FlowAction::Back,ui_text(lang,UiText::BackButton),310,455,180,36});
        break;
    }
    case FlowScreen::Shop: {
        const ShopState empty_shop;
        const auto& s=shop_?*shop_:empty_shop;
        for(unsigned cat=0;cat<kShopCategories;++cat) {
            const auto tier=s.tiers[cat];
            std::string label=std::string(ui_text(lang,shop_category_text(cat)))+" ("+std::to_string(tier)+"/"+std::to_string(kShopMaxTier)+") - ";
            if(tier>=kShopMaxTier)label+=ui_text(lang,UiText::ShopMaxLabel);
            else label+=std::string(ui_text(lang,UiText::ShopCostLabel))+std::to_string(upgrade_cost(cat,tier));
            out.push_back({static_cast<FlowAction>(static_cast<unsigned>(FlowAction::BuyUpgrade0)+cat),
                std::move(label),130,210.0+cat*52.0,540,42});
        }
        out.push_back({FlowAction::Back,ui_text(lang,UiText::BackButton),310,430,180,38});
        break;
    }
    case FlowScreen::Controls:
    case FlowScreen::Credits:
        out.push_back({FlowAction::Back,ui_text(lang,UiText::BackButton),310,430,180,38});
        break;
    case FlowScreen::Ending:
        if(ending_slide_+1<kEndingSlides) {
            out.push_back({FlowAction::NextSlide,ui_text(lang,UiText::EndingNextButton),210,400,180,38});
            out.push_back({FlowAction::Skip,ui_text(lang,UiText::EndingSkipButton),410,400,180,38});
        } else {
            out.push_back({FlowAction::Back,ui_text(lang,UiText::MainMenuButton),310,400,180,38});
        }
        break;
    default:break;
    }
    return out;
}
void PlayerFlow::navigate(int delta) {
    const int n=static_cast<int>(buttons().size());
    if(n)selection_=static_cast<unsigned>((static_cast<int>(selection_)+(delta%n)+n)%n);
}
FlowEffect PlayerFlow::activate() {
    const auto b=buttons();return b.empty()?FlowEffect::None:dispatch(b.at(selection_).action);
}
FlowEffect PlayerFlow::adjust(int delta) {
    if(screen_!=FlowScreen::Settings||!delta)return FlowEffect::None;
    const auto a=buttons().at(selection_).action;
    if(a==FlowAction::Fullscreen)draft_.fullscreen=!draft_.fullscreen;
    else if(a==FlowAction::Language)draft_.language=draft_.language==Language::Russian?Language::English:Language::Russian;
    else if(a==FlowAction::MusicVolume||a==FlowAction::EffectsVolume) {
        auto& level=a==FlowAction::MusicVolume?draft_.music:draft_.effects;
        level=static_cast<unsigned>(std::clamp(static_cast<int>(level)+(delta>0?10:-10),0,100));
    } else return FlowEffect::None;
    return FlowEffect::PreviewSettings;
}
void PlayerFlow::settings_applied() {
    if(screen_==FlowScreen::Settings){settings_=draft_;set(settings_return_);}
}
FlowEffect PlayerFlow::click(Point p) {
    if(!p.inside||!std::isfinite(p.x)||!std::isfinite(p.y))return FlowEffect::None;
    const auto b=buttons();
    for(unsigned i=0;i<b.size();++i)if(p.x>=b[i].x&&p.x<b[i].x+b[i].w&&p.y>=b[i].y&&p.y<b[i].y+b[i].h) {
        selection_=i;
        if(screen_==FlowScreen::Settings&&(b[i].action==FlowAction::MusicVolume||b[i].action==FlowAction::EffectsVolume))
            return adjust(p.x<b[i].x+b[i].w/2?-1:1);
        return dispatch(b[i].action);
    }
    return FlowEffect::None;
}
FlowEffect PlayerFlow::escape() {
    if(playing())return dispatch(FlowAction::Pause);
    if(screen_==FlowScreen::Paused)return dispatch(FlowAction::Resume);
    if(screen_==FlowScreen::Confirm)return dispatch(FlowAction::Cancel);
    if(screen_==FlowScreen::Settings)return dispatch(FlowAction::CancelSettings);
    if(screen_==FlowScreen::Overworld||screen_==FlowScreen::Shop||
       screen_==FlowScreen::Controls||screen_==FlowScreen::Credits||screen_==FlowScreen::Ending)
        return dispatch(FlowAction::Back);
    return dispatch(FlowAction::Quit);
}
FlowEffect PlayerFlow::dispatch(FlowAction a) {
    if(a==FlowAction::Pause&&playing()){set(FlowScreen::Paused);return FlowEffect::None;}
    if(a==FlowAction::Quit&&screen_!=FlowScreen::Confirm) {
        if(screen_==FlowScreen::Settings)return escape();
        return_=screen_;pending_=a;set(FlowScreen::Confirm);return FlowEffect::None;
    }
    // Accept only visible actions. This also prevents Enter/R/menu leakage.
    const auto b=buttons();
    if(a!=FlowAction::Back&&std::none_of(b.begin(),b.end(),[&](const auto& v){return v.action==a;}))return FlowEffect::None;
    switch(a) {
    case FlowAction::Settings:settings_return_=screen_;draft_=settings_;set(FlowScreen::Settings);break;
    case FlowAction::Fullscreen:case FlowAction::MusicVolume:case FlowAction::EffectsVolume:case FlowAction::Language:
        for(unsigned i=0;i<b.size();++i)if(b[i].action==a)selection_=i;
        return adjust(1);
    case FlowAction::ApplySettings:return FlowEffect::ApplySettings;
    case FlowAction::CancelSettings:draft_=settings_;set(settings_return_);return FlowEffect::CancelSettings;
    case FlowAction::Continue:return FlowEffect::Load;
    case FlowAction::Save:return FlowEffect::Save;
    case FlowAction::Start:set(FlowScreen::Playing);return FlowEffect::Reset;
    case FlowAction::Resume:set(FlowScreen::Playing);break;
    case FlowAction::Retry:set(FlowScreen::Playing);return FlowEffect::Retry;
    case FlowAction::NextLevel:set(FlowScreen::Playing);return FlowEffect::NextLevel;
    case FlowAction::Overworld:sub_return_=screen_;set(FlowScreen::Overworld);break;
    case FlowAction::Shop:set(FlowScreen::Shop);break;
    case FlowAction::Controls:sub_return_=screen_;set(FlowScreen::Controls);break;
    case FlowAction::Credits:sub_return_=screen_;set(FlowScreen::Credits);break;
    case FlowAction::Ending:ending_slide_=0;set(FlowScreen::Ending);break;
    case FlowAction::NextSlide:if(ending_slide_+1<kEndingSlides)++ending_slide_;break;
    case FlowAction::Skip:set(FlowScreen::Main);break;
    case FlowAction::Back:
        if(screen_==FlowScreen::Shop)set(FlowScreen::Overworld);
        else if(screen_==FlowScreen::Overworld)set(sub_return_==FlowScreen::Paused?FlowScreen::Paused:FlowScreen::Main);
        else if(screen_==FlowScreen::Controls||screen_==FlowScreen::Credits||screen_==FlowScreen::Ending)set(FlowScreen::Main);
        break;
    case FlowAction::PrevWorld:overworld_world_=overworld_world_>1?overworld_world_-1:5;selection_=0;notice_.clear();break;
    case FlowAction::NextWorld:overworld_world_=overworld_world_<5?overworld_world_+1:1;selection_=0;notice_.clear();break;
    case FlowAction::Restart:case FlowAction::Menu:case FlowAction::Quit:
        return_=screen_;pending_=a;set(FlowScreen::Confirm);break;
    case FlowAction::Cancel:set(return_);break;
    case FlowAction::Accept:
        if(pending_==FlowAction::Quit)return FlowEffect::Quit;
        if(pending_==FlowAction::Menu){set(FlowScreen::Main);break;}
        set(FlowScreen::Playing);return FlowEffect::Reset;
    default: {
        const auto au=static_cast<unsigned>(a);
        const auto sel0=static_cast<unsigned>(FlowAction::SelectLevel0);
        const auto buy0=static_cast<unsigned>(FlowAction::BuyUpgrade0);
        if(au>=sel0&&au<sel0+11&&catalog_) {
            const auto world_levels=levels_in_world(*catalog_,overworld_world_);
            const auto idx=au-sel0;
            if(idx<world_levels.size()) {
                const auto* e=world_levels[idx];
                const CampaignProgress empty_progress;
                const auto& prog=progress_?*progress_:empty_progress;
                if(!unlock_all_levels_&&prog.total_stars<e->stars_required) {
                    notify(ui_text(active_language(),UiText::NoticeNotEnoughStars));
                } else if(!unlock_all_levels_&&!is_level_unlocked(*catalog_,prog,e->map_path)) {
                    notify(ui_text(active_language(),UiText::NoticeLevelLocked));
                } else {
                    selected_map_path_=e->map_path;
                    set(FlowScreen::Playing);
                    return FlowEffect::SelectLevel;
                }
            }
        } else if(au>=buy0&&au<buy0+kShopCategories) {
            selected_shop_category_=au-buy0;
            return FlowEffect::BuyUpgrade;
        }
        break;
    }
    }
    return FlowEffect::None;
}
void PlayerFlow::synchronize(SessionPhase p) {
    if(!playing())return;
    if(p==SessionPhase::AwaitingRetry)set(FlowScreen::Retry);
    else if(p==SessionPhase::GameOver)set(FlowScreen::GameOver);
    else if(p==SessionPhase::Completed)set(FlowScreen::Completed);
}
void PlayerFlow::focus_lost(){if(playing())set(FlowScreen::Paused);else {barrier_=true;release_=true;clock_.clear();}}
std::uint64_t PlayerFlow::ticks(std::uint64_t ns,bool focused) {
    if(!playing()||!focused||barrier_){clock_.clear();barrier_=false;return 0;}
    return clock_.advance(std::min<std::uint64_t>(ns,250000000));
}
bool PlayerFlow::allow_input(bool held) {
    if(!playing())return false;
    if(release_){if(!held)release_=false;return false;}
    return true;
}
} // namespace ag
