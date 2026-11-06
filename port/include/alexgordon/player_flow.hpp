#pragma once
#include "alexgordon/level_session.hpp"
#include <vector>

namespace ag {
// Portable B6b navigation/host policy, not a reconstruction of the original
// widget hierarchy. Evidence and differences: recon/b6b_menu_evidence.md.
enum class FlowScreen { Main, Playing, Paused, Retry, GameOver, Completed, Confirm };
enum class FlowAction { Start, Continue, Save, Resume, Pause, Retry, Restart, Menu, Quit, Accept, Cancel };
enum class FlowEffect { None, Reset, Retry, Load, Save, Quit };
struct FlowButton { FlowAction action; const char* label; double x,y,w,h; };
class PlayerFlow {
public:
    const std::string& notice() const {return notice_;}
    void notify(std::string text) {notice_=std::move(text);}
    void set_continue(bool available) {continue_=available;selection_=0;}
    void loaded() {set(FlowScreen::Playing);}
    void load_failed() {set(FlowScreen::Main);continue_=false;}
    FlowScreen screen() const { return screen_; }
    bool playing() const { return screen_==FlowScreen::Playing; }
    const char* title() const;
    std::vector<FlowButton> buttons() const;
    unsigned selection() const { return selection_; }
    void navigate(int delta);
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
    FlowAction pending_=FlowAction::Quit;
    std::string notice_;
    unsigned selection_=0;
    bool barrier_=true,release_=true,continue_=false;
    SimulationClock clock_;
    void set(FlowScreen);
};
} // namespace ag
