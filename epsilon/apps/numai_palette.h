#pragma once

#include <escher/theme/color_picker.h>
#include <ion/storage/file_system.h>
#include <string.h>

#include <array>

namespace NumaiPalette {

constexpr char k_recordName[] = "numaipalette.sys";
constexpr char k_magic[] = "NAI1";
using Component = Escher::ThemeComponent;

// Wire order matches NumaiPalette in the standalone application. Storage
// records are unaligned, so encode RGB565 explicitly as little endian bytes.
inline Ion::Storage::Record Prepare() {
  using namespace Ion::Storage;
  auto& store = FileSystem::sharedFileSystem;
  constexpr Component colors[] = {
      Component::DefaultBackground, Component::TextDefault,
      Component::TextGrayDark, Component::WallScreen,
      Component::BorderGrayMiddle, Component::TitleBar,
      Component::SurfaceSelect, Component::ExpressionRequiredPlaceholder,
      Component::CellOdd, Component::InactiveTabSelected,
      Component::BackgroundBoxTitle, Component::Curve,
      Component::TextWhite, Component::TextWhite};
  uint8_t payload[6 + 2 * std::size(colors)] = {0, 'N', 'A', 'I', '1', 1};
  for (size_t i = 0; i < std::size(colors); i++) {
    uint16_t color = Escher::ColorPicker::Resolve(colors[i]);
    payload[6 + 2 * i] = color & 0xff;
    payload[7 + 2 * i] = color >> 8;
  }

  Record previous = store->recordNamed(k_recordName);
  if (!previous.isNull()) {
    auto old = previous.value();
    if (old.size != sizeof(payload) ||
        memcmp(static_cast<const uint8_t*>(old.buffer) + 1, k_magic, 4) ||
        !previous.tryToDestroy()) {
      return Record();
    }
  }
  if (store->createRecordWithExtension("numaipalette", systemExtension,
                                       payload, sizeof(payload)) !=
      Record::ErrorStatus::None) {
    return Record();
  }
  return store->recordNamed(k_recordName);
}

}  // namespace NumaiPalette
