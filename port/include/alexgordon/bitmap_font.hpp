#pragma once
#include "alexgordon/resources.hpp"
#include "alexgordon/quad_renderer.hpp"
#include <optional>

namespace ag {
// Portable subset of sexy133 ImageFont/DescParser. Shipped scripts use one layer;
// this reader also supports multiple layers in creation order. Not an ABI port.
struct FontGlyph {
    int width=0, x=0,y=0,w=0,h=0, offset_x=0,offset_y=0;
    bool defined=false;
};
struct FontLayer {
    std::string name,image_path;
    std::shared_ptr<const Image> image;
    int ascent=0,ascent_padding=0,line_spacing_offset=0,point_size=0,height=0;
    int offset_x=0,offset_y=0,spacing=0;
    std::array<FontGlyph,256> glyphs{};
    std::map<unsigned,int> kerning; // byte pair: first*256+second
};
struct BitmapFont {
    std::vector<FontLayer> layers;
    int point_size=0;
    double ascent() const;
    double ascent_padding() const;
    double line_height() const;
};
BitmapFont read_bitmap_font(const std::vector<std::uint8_t>& bytes,
    const std::string& name="bitmap font",const ReaderLimits& limits={});
BitmapFont load_bitmap_font(const AssetSource&,const Manifest&,const std::string& font_id);
struct TextClip {double x=0,y=0,width=800,height=600;};
struct TextStyle {
    double x=0,y=0,scale=1,max_width=0; // y is top of line; max_width<=0 disables wrap.
    double line_step=0; // Unscaled explicit baseline step; zero uses font line height.
    std::optional<TextClip> clip=TextClip{};
    std::array<std::uint8_t,4> color{255,255,255,255};
};
struct TextLayout {
    std::vector<DrawQuad> quads;
    double width=0,height=0;
    std::size_t lines=0,missing_glyphs=0;
};
// UTF-8 to CP1251 byte-slot mapping; malformed/unavailable scalars become '?'.
// Greedy word wrap and hard splitting of long words are portable UI policy.
TextLayout layout_text(const BitmapFont&,std::string_view utf8,const TextStyle& style={});
double measure_text(const BitmapFont&,std::string_view utf8,double scale=1);
} // namespace ag
