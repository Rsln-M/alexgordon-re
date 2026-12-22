#pragma once
#include "alexgordon/bitmap_font.hpp"
#include "alexgordon/level_session.hpp"
#include "alexgordon/settings.hpp"

namespace ag {
// Read-only presentation projection. Authored HUD/tutorial geometry and numeric
// formatting: recon/b6a_hud_evidence.md. Host recovery strings remain portable.
struct HudState {
    std::uint32_t score=0,stars=0;
    unsigned lives=3;
    float health=4,air=0,maximum_air=40000;
    unsigned world=1,level=1;
    SessionPhase phase=SessionPhase::Playing;
    unsigned oxygen_ticks=0; // Visual-only fade, 0..20, independent of rendering.
    const GuidanceSpawn* prompt=nullptr;
    unsigned prompt_ticks=0;
    Language language=Language::Russian;
    // M5.3: bonus mode [condition] timer/counter (0x478a90) & active [bonus] powerup timers (0x47ddc0).
    bool collection_goal_mode=false;
    std::uint32_t collected=0;
    std::size_t total_goal_coins=0;
    unsigned bonus_ticks_remaining=0;
    unsigned freeze_ms=0,sleep_ms=0,lava_boots_ms=0,ice_boots_ms=0;
};
struct HudLabel {std::string role,text;double x=0,baseline=0;};
struct HudFrame {
    std::vector<DrawQuad> quads;
    std::vector<HudLabel> labels;
    std::size_t missing_glyphs=0;
};
class GameplayHud {
public:
    explicit GameplayHud(const AssetSource&);
    HudFrame frame(const HudState&) const;
private:
    IniFile hud_,tutorial_;
    BitmapFont general_,text_,stage_;
    std::map<std::string,std::shared_ptr<const Image>> images_;
    std::map<std::string,std::shared_ptr<const Image>> tutorial_images_;
    std::array<std::shared_ptr<const Image>,4> powerup_icons_;
    int number(const IniFile&,const std::string&,const std::string&) const;
    const Image& image(const std::string&) const;
};
HudState hud_state(const LevelSession&,unsigned oxygen_ticks,unsigned world=1,unsigned level=1);
unsigned advance_oxygen_fade(unsigned ticks,bool swimming);
} // namespace ag
