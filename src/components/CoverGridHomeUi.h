#pragma once

#include <array>
#include <string>
#include <vector>

#include "AppCapabilities.h"
#include "HomeCoverCache.h"
#include "RecentBooksStore.h"
#include "UiAppHost.h"
#include "components/bars/tab-bar.h"
#include "components/media/book-card.h"
#include "components/media/cover-grid.h"

enum class CoverGridTab : uint8_t { Browse, Library, Plugins, Apps, Transfer, Settings };

constexpr bool coverGridTabPresent(const CoverGridTab tab, const bool hasPlugins) {
  if (tab == CoverGridTab::Plugins) return hasPlugins;
  if (tab == CoverGridTab::Apps) return CROSSINK_APP_HAS_APPS != 0;
  return true;
}

constexpr int coverGridTabCount(const bool hasPlugins) {
  int count = 0;
  for (int i = 0; i <= static_cast<int>(CoverGridTab::Settings); ++i) {
    if (coverGridTabPresent(static_cast<CoverGridTab>(i), hasPlugins)) ++count;
  }
  return count;
}

constexpr CoverGridTab coverGridTabAt(const int index, const bool hasPlugins) {
  int seen = 0;
  for (int i = 0; i <= static_cast<int>(CoverGridTab::Settings); ++i) {
    const auto tab = static_cast<CoverGridTab>(i);
    if (!coverGridTabPresent(tab, hasPlugins)) continue;
    if (seen++ == index) return tab;
  }
  return CoverGridTab::Settings;
}

constexpr int coverGridTabIndex(const CoverGridTab tab, const bool hasPlugins) {
  int index = 0;
  for (int i = 0; i < static_cast<int>(tab); ++i) {
    if (coverGridTabPresent(static_cast<CoverGridTab>(i), hasPlugins)) ++index;
  }
  return index;
}

class CoverGridHomeUi final : public UiAppHost<16, 1> {
 public:
  using UiScreen = UiAppHost<16, 1>::Screen;
  static constexpr int THUMB_HEIGHT = 400;
  static constexpr int GRID_COLUMNS = 3;
  static constexpr int GRID_ROWS = 2;
  static constexpr int MAX_BOOKS = 1 + GRID_COLUMNS * GRID_ROWS;
  static_assert(MAX_BOOKS <= HomeCoverCache::MAX_COVERS);
  explicit CoverGridHomeUi(GfxRenderer& renderer);
  void begin(const std::vector<RecentBook>& books, bool hasPlugins, bool hasContinueReading, float featuredProgress);
  void refreshCoverPaths();
  void setSelection(int selection) { selected = selection; }
  int selectedAction(const MappedInputManager& input);
  void cancelTouch();
  // Exact generation size for a slot, recorded during draw. Rescaling a
  // dithered 1-bit image aliases badly.
  int thumbWidthFor(size_t index) const;
  int thumbHeightFor(size_t index) const;
  bool takeThumbHeightsChanged();

 private:
  static void screenFn(UiScreen& screen, void* user);
  static void onAction(const freeink::ui::ActionEvent& event, void* user);
  void draw(UiScreen& screen);
  void drawHeaderBand();
  void drawEmpty(UiScreen& screen);
  void drawCurrent(UiScreen& screen, freeink::ui::Rect rect, int coverRowHeight);
  void drawGrid(UiScreen& screen);
  freeink::ui::Rect layoutGrid(freeink::ui::Rect rect);
  void drawTabs(UiScreen& screen, freeink::ui::Rect rect);
  bool paintFramedCover(freeink::ui::DrawTarget& target, freeink::ui::Rect rect, size_t index);
  void refreshCoverPath(size_t index);
  void noteThumbSize(size_t index, int slotWidth, int slotHeight);

  HomeCoverCache coverCache;
  GfxRenderer& renderer;
  const std::vector<RecentBook>* books = nullptr;
  std::array<std::string, MAX_BOOKS> coverPaths;
  std::array<int, MAX_BOOKS> thumbWidths{};
  std::array<int, MAX_BOOKS> thumbHeights{};
  bool thumbHeightsChanged = false;
  int selected = 0;
  int pending = -1;
  int progress = -1;
  bool hasPlugins = false;
  char progressText[12]{};
  // Component styles and interaction tables stay off the render task's stack.
  freeink::ui::BookCardProps card;
  freeink::ui::CoverGridProps grid;
  freeink::ui::Rect gridBounds{};
  freeink::ui::TabBarProps tabs;
  std::array<freeink::ui::TabItem, 6> tabItems;
};
