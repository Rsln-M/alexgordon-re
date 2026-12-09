#include "alexgordon/shop.hpp"

namespace ag {
namespace {
constexpr std::array<std::uint32_t, kShopMaxTier> kTierCosts{3000, 9000, 15000, 21000, 27000};
}

std::uint32_t upgrade_cost(unsigned category, std::uint8_t current_tier) {
    if (category >= kShopCategories || current_tier >= kShopMaxTier) return 0;
    return kTierCosts[current_tier];
}

bool can_buy(const ShopState& s, unsigned category) {
    if (category >= kShopCategories) return false;
    const auto tier = s.tiers[category];
    if (tier >= kShopMaxTier) return false;
    return s.coins >= upgrade_cost(category, tier);
}

bool buy_upgrade(ShopState& s, unsigned category) {
    if (!can_buy(s, category)) return false;
    s.coins -= upgrade_cost(category, s.tiers[category]);
    s.tiers[category] = static_cast<std::uint8_t>(s.tiers[category] + 1);
    return true;
}

bool shop_complete(const ShopState& s) {
    for (auto t : s.tiers) {
        if (t < kShopMaxTier) return false;
    }
    return true;
}

} // namespace ag
