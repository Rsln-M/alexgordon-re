#pragma once
#include "alexgordon/level_session.hpp"
#include "alexgordon/settings.hpp"
#include <vector>

namespace ag {
// Portable B6b navigation/host policy, not a reconstruction of the original
// widget hierarchy. Evidence and differences: recon/b6b_menu_evidence.md.
enum class FlowScreen { Main, Playing, Paused, Retry, GameOver, Completed, Confirm, Settings };
enum class FlowAction { Start, Continue, Save, Resume, Pause, Retry, Restart, NextLevel, Menu, Quit, Accept, Cancel,
    Settings, Fullscreen, MusicVolume, EffectsVolume, ApplySettings, CancelSettings };
enum class FlowEffect { None, Reset, Retry, NextLevel, Load, Save, Quit, PreviewSettings, ApplySettings, CancelSettings };
struct FlowButton { FlowAction action; std::string label; double x,y,w,h; };
class PlayerFlow {
public:
    const std::string& notice() const {return notice_;}
    void notify(std::string text) {notice_=std::move(text);}
    void set_continue(bool available) {continue_=available;selection_=0;}
    void set_next_level(bool available) {has_next_level_=available;}
    void loaded() {set(FlowScreen::Playing);}
    void load_failed() {set(FlowScreen::Main);continue_=false;}
    FlowScreen screen() const { return screen_; }
    bool playing() const { return screen_==FlowScreen::Playing; }
    const char* title() const;
    std::vector<FlowButton> buttons() const;
    unsigned selection() const { return selection_; }
    void navigate(int delta);
    FlowEffect adjust(int delta);
    void set_settings(Settings s) {settings_=draft_=s;}
    const Settings& settings() const {return settings_;}
    const Settings& draft_settings() const {return draft_;}
    void settings_applied();
    bool menu_context() const {return screen_==FlowScreen::Main||
        (screen_==FlowScreen::Settings&&settings_return_==FlowScreen::Main)||
        (screen_==FlowScreen::Confirm&&return_==FlowScreen::Main);}
    void audio_available(bool available) {audio_available_=available;}
    bool audio_available() const {return audio_available_;}
    FlowEffect activate();
    FlowEffect click(Point logical);
    FlowEffect escape();
    FlowEffect dispatch(FlowAction);
    void synchronize(SessionPhase);
    void focus_lost();
    // Discard transition-frame time and partial ticks; block held gameplay
    // keys until a full release after any screen transition.
    std::uint64_t ticks(std::uint64_t elapsed_ns,bool focused);
    bool allow_input(bool any_gameplay_key);
private:
    FlowScreen screen_=FlowScreen::Main,return_=FlowScreen::Main;
    FlowScreen settings_return_=FlowScreen::Main;
    Settings settings_,draft_;
    FlowAction pending_=FlowAction::Quit;
    std::string notice_;
    unsigned selection_=0;
    bool barrier_=true,release_=true,continue_=false,has_next_level_=false;
    bool audio_available_=true;
    SimulationClock clock_;
    void set(FlowScreen);
};
} // namespace ag
