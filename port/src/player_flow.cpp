#include "alexgordon/player_flow.hpp"
#include <algorithm>
#include <cmath>

namespace ag {
void PlayerFlow::set(FlowScreen s) {
    notice_.clear();screen_=s;selection_=0;barrier_=true;release_=true;clock_.clear();
}
const char* PlayerFlow::title() const {
    switch(screen_) {
    case FlowScreen::Main:return "Алекс Гордон";
    case FlowScreen::Paused:return "Пауза";
    case FlowScreen::Retry:return "Потеряна жизнь";
    case FlowScreen::GameOver:return "Игра окончена";
    case FlowScreen::Completed:return "Уровень пройден";
    case FlowScreen::Settings:return "Настройки";
    case FlowScreen::Confirm:
        return pending_==FlowAction::Quit?"Выйти из игры?":pending_==FlowAction::Menu?"Вернуться в меню?":"Начать заново?";
    default:return "";
    }
}
std::vector<FlowButton> PlayerFlow::buttons() const {
    std::vector<FlowButton> out;
    auto add=[&](FlowAction a,std::string label){out.push_back({a,std::move(label),220,210+44.0*out.size(),360,40});};
    switch(screen_) {
    case FlowScreen::Playing:out.push_back({FlowAction::Pause,"Меню",706,9,94,35});break;
    case FlowScreen::Main:if(continue_)add(FlowAction::Continue,"Продолжить");add(FlowAction::Start,"Новая игра");add(FlowAction::Settings,"Настройки");add(FlowAction::Quit,"Выход");break;
    case FlowScreen::Paused:add(FlowAction::Resume,"Продолжить");add(FlowAction::Save,"Сохранить");add(FlowAction::Settings,"Настройки");add(FlowAction::Restart,"Начать заново");add(FlowAction::Menu,"Главное меню");add(FlowAction::Quit,"Выход");break;
    case FlowScreen::Settings:
        add(FlowAction::Fullscreen,draft_.fullscreen?"Полный экран: да":"Полный экран: нет");
        add(FlowAction::MusicVolume,"Музыка: "+std::to_string(draft_.music));
        add(FlowAction::EffectsVolume,"Звуки: "+std::to_string(draft_.effects));
        add(FlowAction::ApplySettings,"Применить");add(FlowAction::CancelSettings,"Отмена");break;
    case FlowScreen::Retry:add(FlowAction::Retry,"Повторить");add(FlowAction::Menu,"Главное меню");break;
    case FlowScreen::GameOver:add(FlowAction::Restart,"Новая игра");add(FlowAction::Menu,"Главное меню");break;
    case FlowScreen::Completed:
        if(has_next_level_)add(FlowAction::NextLevel,"Следующий уровень");
        add(FlowAction::Restart,"Новая игра");add(FlowAction::Menu,"Главное меню");break;
    case FlowScreen::Confirm:add(FlowAction::Cancel,"Отмена");add(FlowAction::Accept,"Да");break;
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
    if(std::none_of(b.begin(),b.end(),[&](const auto& v){return v.action==a;}))return FlowEffect::None;
    switch(a) {
    case FlowAction::Settings:settings_return_=screen_;draft_=settings_;set(FlowScreen::Settings);break;
    case FlowAction::Fullscreen:case FlowAction::MusicVolume:case FlowAction::EffectsVolume:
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
    case FlowAction::Restart:case FlowAction::Menu:case FlowAction::Quit:
        return_=screen_;pending_=a;set(FlowScreen::Confirm);break;
    case FlowAction::Cancel:set(return_);break;
    case FlowAction::Accept:
        if(pending_==FlowAction::Quit)return FlowEffect::Quit;
        if(pending_==FlowAction::Menu){set(FlowScreen::Main);break;}
        set(FlowScreen::Playing);return FlowEffect::Reset;
    default:break;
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
