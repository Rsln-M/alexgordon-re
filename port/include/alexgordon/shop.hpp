#pragma once
#include <array>
#include <cstdint>

namespace ag {

enum class ShopCategory : unsigned { Land = 0, Home = 1, Veranda = 2, Ship = 3 };

constexpr unsigned kShopCategories = 4;
constexpr unsigned kShopMaxTier = 5;

struct ShopState {
    std::array<std::uint8_t, kShopCategories> tiers{0, 0, 0, 0};
    std::uint32_t coins = 0;
};

// Verified from mnShop _iCost in Resources.xml + CShopMenu::ctor (0x4aa6e0).
std::uint32_t upgrade_cost(unsigned category, std::uint8_t current_tier);
bool can_buy(const ShopState&, unsigned category);
bool buy_upgrade(ShopState&, unsigned category);
bool shop_complete(const ShopState&);

} // namespace ag
