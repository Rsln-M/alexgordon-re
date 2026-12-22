#pragma once
#include "alexgordon/level_catalog.hpp"
#include "alexgordon/level_session.hpp"
#include "alexgordon/localization.hpp"
#include "alexgordon/settings.hpp"
#include "alexgordon/shop.hpp"
#include <string>
#include <vector>

namespace ag {
// Portable B6b/B8f navigation/host policy, not a reconstruction of the original
// widget hierarchy. Evidence and differences: recon/b6b_menu_evidence.md, recon/b8f_evidence.md.
enum class FlowScreen {
    Main, Playing, Paused, Retry, GameOver, Completed, Confirm, Settings,
    Overworld, Shop, Controls, Credits, Ending
};
enum class FlowAction {
    Start, Continue, Save, Resume, Pause, Retry, Restart, NextLevel, Menu, Quit, Accept, Cancel,
    Settings, Fullscreen, MusicVolume, EffectsVolume, Language, ApplySettings, CancelSettings,
    Overworld, Shop, Controls, Credits, Back,
    PrevWorld, NextWorld,
    SelectLevel0, SelectLevel1, SelectLevel2, SelectLevel3, SelectLevel4, SelectLevel5,
    SelectLevel6, SelectLevel7, SelectLevel8, SelectLevel9, SelectLevel10,
    BuyUpgrade0, BuyUpgrade1, BuyUpgrade2, BuyUpgrade3,
    NextSlide, Skip, Ending
};
enum class FlowEffect {
    None, Reset, Retry, NextLevel, Load, Save, Quit,
    PreviewSettings, ApplySettings, CancelSettings,
    SelectLevel, BuyUpgrade
};
struct FlowButton { FlowAction action; std::string label; double x,y,w,h; };
struct LevelSummary {
    std::string level_id;
    bool bonus=false;
    std::uint32_t score=0,collected=0,total_coins=0,stars=0,secrets=0;
};
class PlayerFlow {
public:
    const std::string& notice() const {return notice_;}
    void notify(std::string text) {notice_=std::move(text);}
    void set_continue(bool available) {continue_=available;selection_=0;}
    void set_next_level(bool available) {has_next_level_=available;}
    void set_campaign(const std::vector<LevelEntry>* catalog,const CampaignProgress* progress) {
        catalog_=catalog;progress_=progress;
    }
    void set_unlock_all_levels(bool unlock_all) {unlock_all_levels_=unlock_all;}
    bool unlock_all_levels() const {return unlock_all_levels_;}
    void set_shop(const ShopState* shop) {shop_=shop;}
    void set_level_summary(LevelSummary summary) {summary_=std::move(summary);}
    const LevelSummary& level_summary() const {return summary_;}
    void set_final_level(bool final_level) {final_level_=final_level;}
    bool final_level() const {return final_level_;}
    unsigned overworld_world() const {return overworld_world_;}
    const std::string& selected_map_path() const {return selected_map_path_;}
    unsigned selected_shop_category() const {return selected_shop_category_;}
    unsigned ending_slide() const {return ending_slide_;}
    const std::vector<LevelEntry>* catalog() const {return catalog_;}
    const CampaignProgress* progress() const {return progress_;}
    const ShopState* shop() const {return shop_;}
    void loaded() {set(FlowScreen::Playing);}
    void load_failed() {set(FlowScreen::Main);continue_=false;}
    FlowScreen screen() const { return screen_; }
    bool playing() const { return screen_==FlowScreen::Playing; }
    Language active_language() const { return screen_==FlowScreen::Settings?draft_.language:settings_.language; }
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
        screen_==FlowScreen::Overworld||screen_==FlowScreen::Shop||
        screen_==FlowScreen::Controls||screen_==FlowScreen::Credits||screen_==FlowScreen::Ending||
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
    FlowScreen settings_return_=FlowScreen::Main,sub_return_=FlowScreen::Main;
    Settings settings_,draft_;
    FlowAction pending_=FlowAction::Quit;
    std::string notice_,selected_map_path_;
    const std::vector<LevelEntry>* catalog_=nullptr;
    const CampaignProgress* progress_=nullptr;
    const ShopState* shop_=nullptr;
    LevelSummary summary_;
    unsigned selection_=0,overworld_world_=1,selected_shop_category_=0,ending_slide_=0;
    bool barrier_=true,release_=true,continue_=false,has_next_level_=false,final_level_=false;
    bool audio_available_=true,unlock_all_levels_=false;
    SimulationClock clock_;
    void set(FlowScreen);
};
} // namespace ag
