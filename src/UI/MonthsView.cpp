#include "UI/MonthsView.h"

#include "UI/MonthPalette.h"

#include <algorithm>
#include <cstddef>
#include <string>
#include <utility>

using namespace QTip;

namespace {

constexpr float kSidePadding = 18.0f;
constexpr float kHeaderHeight = 58.0f;
constexpr float kTileGap = 12.0f;

ButtonStyle makeYearButtonStyle(const Font& font) {
    ButtonStyle buttonStyle{font};
    buttonStyle.color = {38, 38, 38};
    buttonStyle.hoverColor = {55, 55, 55};
    buttonStyle.pressedColor = {70, 70, 70};
    buttonStyle.disabledColor = {24, 24, 24};
    return std::move(buttonStyle);
}

} // namespace

MonthsView::MonthsView(
    const Rect rect,
    DatabaseManager& manager,
    Font& font,
    int& selectedMonth,
    int& selectedYear,
    std::function<void()> selectionChanged
)
    : _manager(manager),
      _font(font),
      _selectedMonth(selectedMonth),
      _selectedYear(selectedYear),
      _selectionChanged(std::move(selectionChanged)) {
    const ButtonStyle buttonStyle = makeYearButtonStyle(_font);

    _previousYearButton = std::make_unique<Button>(
        Rect{},
        "◀",
        buttonStyle
    );
    _nextYearButton = std::make_unique<Button>(
        Rect{},
        "▶",
        buttonStyle
    );

    _previousYearButton->setOnClick([this] {
        selectYear(-1);
    });
    _nextYearButton->setOnClick([this] {
        selectYear(1);
    });

    _rect = rect;
    _preferredRect = rect;

    refreshData();
    layout();
}

void MonthsView::refreshData() {
    _years = _manager.availableYears();

    if (std::ranges::find(_years, _selectedYear) == _years.end()) {
        _years.push_back(_selectedYear);
        std::ranges::sort(_years);
    }

    for (auto& tile : _tiles) {
        tile.available = false;
        tile.total = 0;
        tile.detail = "No saved data";
    }

    for (const int month : _manager.availableMonths(_selectedYear)) {
        if (month < 1 || month > 12) {
            continue;
        }

        Database* database = _manager.get(_selectedYear, month);
        if (!database) {
            continue;
        }

        MonthTile& tile = _tiles[static_cast<std::size_t>(month - 1)];
        tile.available = true;
        tile.total = database->total();
        tile.detail = std::to_string(tile.total) + " kr";
    }

    int64_t yearTotal = 0;
    for (const auto& tile : _tiles) {
        yearTotal += tile.total;
    }

    _cachedYear = _selectedYear;
    _cachedYearText = std::to_string(_selectedYear);
    _cachedYearTotalText = "Total: " + std::to_string(yearTotal);
    _cachedManagerRevision = _manager.revision();
}

void MonthsView::layout() {
    const float width = std::max(0.0f, _rect.size.x);
    const float height = std::max(0.0f, _rect.size.y);

    const float offset = std::max(static_cast<float>(_cachedYearTotalText.size()) * 19.2f, 116.0f) - 40.0f;

    _previousYearButton->setRect({
        _rect.origin.x + width - offset,
        _rect.origin.y + 12.0f,
        32.0f,
        32.0f
    });

    _nextYearButton->setRect({
        _rect.origin.x + width - 38.0f,
        _rect.origin.y + 12.0f,
        32.0f,
        32.0f
    });

    const float gridX = _rect.origin.x + kSidePadding;
    const float gridY = _rect.origin.y + kHeaderHeight;
    const float gridWidth = std::max(0.0f, width - 2.0f * kSidePadding);
    const float gridHeight = std::max(0.0f, height - kHeaderHeight - 16.0f);

    const float tileWidth =
        std::max(0.0f, (gridWidth - 2.0f * kTileGap) / 3.0f);
    const float tileHeight =
        std::max(48.0f, (gridHeight - 3.0f * kTileGap) / 4.0f);

    for (std::size_t i = 0; i < _tiles.size(); ++i) {
        const auto column = static_cast<float>(i % 3);
        const auto row = static_cast<float>(i / 3);

        _tiles[i].rect = {
            gridX + column * (tileWidth + kTileGap),
            gridY + row * (tileHeight + kTileGap),
            tileWidth,
            tileHeight
        };
    }
}

void MonthsView::selectYear(const int direction) {
    if (direction == 0 || _years.empty()) {
        return;
    }

    const auto current = std::ranges::find(_years, _selectedYear);
    if (current == _years.end()) {
        return;
    }

    const auto index = static_cast<std::ptrdiff_t>(
        current - _years.begin()
    );
    const auto nextIndex = index + direction;

    if (nextIndex < 0 ||
        nextIndex >= static_cast<std::ptrdiff_t>(_years.size())) {
        return;
    }

    const int nextYear = _years[static_cast<std::size_t>(nextIndex)];
    if (nextYear == _selectedYear) {
        return;
    }

    _selectedYear = nextYear;

    const std::vector<int> months =
        _manager.availableMonths(_selectedYear);

    if (std::ranges::find(months, _selectedMonth) == months.end() &&
        !months.empty()) {
        _selectedMonth = months.front();
    }

    refreshData();

    if (_selectionChanged) {
        _selectionChanged();
    }
}

void MonthsView::selectMonth(const int month) const {
    if (month < 1 || month > 12) {
        return;
    }

    const MonthTile& tile = _tiles[static_cast<std::size_t>(month - 1)];
    if (!tile.available || month == _selectedMonth) {
        return;
    }

    _selectedMonth = month;

    if (_selectionChanged) {
        _selectionChanged();
    }
}

bool MonthsView::handleEvent(const Event& event) {
    if ((event.type == EventType::MouseButtonPressed ||
         event.type == EventType::MouseButtonReleased) &&
        event.mouseButton.button != MouseButton::Left) {
        return true;
    }

    const auto yearIt = std::ranges::find(_years, _selectedYear);
    const bool canGoPrevious =
        yearIt != _years.end() && yearIt != _years.begin();
    const bool canGoNext =
        yearIt != _years.end() && yearIt + 1 != _years.end();

    _previousYearButton->setDisabled(!canGoPrevious);
    _nextYearButton->setDisabled(!canGoNext);

    if (!_previousYearButton->handleEvent(event)) {
        return false;
    }

    if (!_nextYearButton->handleEvent(event)) {
        return false;
    }

    if (event.type != EventType::MouseButtonReleased ||
        event.mouseButton.button != MouseButton::Left) {
        return true;
    }

    const Point position = event.mouseButton.position;

    for (std::size_t i = 0; i < _tiles.size(); ++i) {
        if (_tiles[i].available &&
            _tiles[i].rect.isPointInside(position)) {
            selectMonth(static_cast<int>(i) + 1);
            return false;
        }
    }

    return true;
}

void MonthsView::tick(Clock&, double) {
    if (_cachedYear != _selectedYear ||
        _cachedManagerRevision != _manager.revision()) {
        refreshData();
    }
}

Point MonthsView::minimumSize() const {
    return {260.0f, 250.0f};
}

Point MonthsView::preferredSize() const {
    return _preferredRect.size;
}

void MonthsView::resize(const Point size) {
    setRect({_rect.origin, size});
}

void MonthsView::reposition(const Point position) {
    setRect({position, _rect.size});
}

void MonthsView::setRect(const Rect rect) {
    _rect = rect;
    _preferredRect = rect;
    layout();
}

const Rect& MonthsView::rect() {
    return _rect;
}

void MonthsView::renderImpl(Window& window) {
    window->renderText(
        _font,
        "Months",
        _rect.origin.x + kSidePadding,
        _rect.origin.y + 17.0f,
        Color::white
    );

    const auto yearIt = std::ranges::find(_years, _selectedYear);
    const bool canGoPrevious = yearIt != _years.end() &&
        yearIt != _years.begin();
    const bool canGoNext = yearIt != _years.end() &&
        yearIt + 1 != _years.end();

    _previousYearButton->setDisabled(!canGoPrevious);
    _nextYearButton->setDisabled(!canGoNext);

    _previousYearButton->render(window);
    _nextYearButton->render(window);

    const Rect& previousYearRect = _previousYearButton->rect();
    const float yearTextWidth = static_cast<float>(_cachedYearText.size()) * 9.6f;
    const float yearTotalTextWidth = static_cast<float>(_cachedYearTotalText.size()) * 9.6f;
    const float offset = std::max(yearTextWidth, yearTotalTextWidth) - 48.0f;

    window->renderText(
        _font,
        _cachedYearText.c_str(),
        previousYearRect.origin.x + offset +
            (42.0f - yearTextWidth) * 0.5f,
        _rect.origin.y + 9.0f,
        Color::white
    );

    window->renderText(
        _font,
        _cachedYearTotalText.c_str(),
        previousYearRect.origin.x + offset +
            (42.0f - yearTotalTextWidth) * 0.5f,
        _rect.origin.y + 25.0f,
        Color::white
    );

    for (std::size_t i = 0; i < _tiles.size(); ++i) {
        const MonthTile& tile = _tiles[i];
        const bool selected =
            tile.available && static_cast<int>(i) + 1 == _selectedMonth;

        const Color background = selected
            ? Color{48, 48, 48}
            : Color{29, 29, 29};

        window->setRenderColor(background);
        window->renderRoundedRect(tile.rect, 9);

        const Rect accent{
            tile.rect.origin.x,
            tile.rect.origin.y + 8.0f,
            5.0f,
            std::max(0.0f, tile.rect.size.y - 16.0f)
        };

        window->setRenderColor(
            tile.available
                ? MonthPalette::color(static_cast<int>(i) + 1)
                : Color{65, 65, 65}
        );
        window->renderRoundedRect(accent, 3);

        const Color primary = tile.available
            ? Color::white
            : Color{115, 115, 115};

        window->renderText(
            _font,
            MonthPalette::names[i].data(),
            tile.rect.origin.x + 16.0f,
            tile.rect.origin.y + 12.0f,
            primary
        );

        window->renderText(
            _font,
            tile.detail.c_str(),
            tile.rect.origin.x + 16.0f,
            tile.rect.origin.y + 43.0f,
            tile.available ? Color{185, 185, 185} : Color{95, 95, 95}
        );

        if (selected) {
            window->setRenderColor(MonthPalette::color(static_cast<int>(i) + 1));
            window->renderRoundedRect(
                {
                    tile.rect.origin.x + tile.rect.size.x - 12.0f,
                    tile.rect.origin.y + 12.0f,
                    6.0f,
                    6.0f
                },
                3
            );
        }
    }
}