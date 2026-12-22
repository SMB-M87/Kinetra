#pragma once

#include <kinetra/view/ui/explain.h>

namespace kinetra::ui {

inline kinetra::ui::CardCatalog kinetra_cards() {
    return kinetra::ui::CardCatalog({
        kinetra::ui::ExplainCard{
            "kinetra.settings.view",
            "View",
            "The angle you look from: straight down (2D), tilted (2.5D) or in perspective (3D).",
            "Only the camera moves; the world stays the same and goes on.",
            "Press TAB to go to the next view.",
            "tools/cards/settings.md#the-settings-panel",
        },
    });
}

}
