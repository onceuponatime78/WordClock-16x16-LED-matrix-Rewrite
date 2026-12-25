#include "WledFx.h"

#include "wled.h"

byte errorFlag = 0, lastRandomIndex = 0;
bool stateChanged = false;
bool gammaCorrectCol = true;
bool useHarmonicRandomPalette = true;
WS2812FX strip;
uint8_t blendingStyle = 0, paletteBlend = 0, randomPaletteChangeTime = 5;

std::vector<CRGBPalette16> customPalettes;  // not used
std::vector<UsermodPalette> usermodPalettes;

// Leaves enough heap for WiFi and the web server.
static constexpr size_t KEEP_FREE = 40 * 1024;

void *allocate_buffer(size_t size, uint32_t type) {
    if (ESP.getMaxAllocHeap() < size || ESP.getFreeHeap() < size + KEEP_FREE) return nullptr;
    return type & BFRALLOC_CLEAR ? calloc(1, size) : malloc(size);
}

void WS2812FX::render(Segment &seg) {
    now = millis();
    _currentSegment = &seg;
    seg.resetIfRequired();
    seg.beginDraw();
    _mode[seg.mode]();
    seg.call++;
    Segment::handleRandomPalette();
}

void WS2812FX::copyPixels(const Segment &seg, uint32_t *to) const {
    const int width = seg.width(), height = seg.height(), virtualWidth = seg.virtualWidth(), virtualHeight = seg.virtualHeight();
    for (int y = 0; y < height; y++) {
        int row = seg.reverse_y ? height - 1 - y : y;
        if (row >= virtualHeight) row = height - 1 - row;  // mirrored half
        for (int x = 0; x < width; x++) {
            int column = seg.reverse ? width - 1 - x : x;
            if (column >= virtualWidth) column = width - 1 - column;
            *to++ = gamma32(seg.pixels[column + row * virtualWidth]) & 0xffffff;
        }
    }
}

namespace WledFx {

static Segment *segment = nullptr;
static uint32_t *output = nullptr;

int effectCount() { return strip.getModeCount(); }

const char *info(int effect) {
    if (effect < 0 || effect >= effectCount()) return nullptr;
    const char *data = strip.getModeData(effect);
    return strncmp(data, "RSVD", 4) ? data : nullptr;
}

int paletteCount() { return FIXED_PALETTE_COUNT; }

const char *paletteNames() { return JSON_palette_names; }

static int modeDefault(int effect, const char *name, int otherwise) {
    int value = extractModeDefaults(effect, name);
    return value >= 0 ? value : otherwise;
}

void loadDefaults(Settings &s) {
    s.speed = modeDefault(s.effect, "sx", DEFAULT_SPEED);
    s.intensity = modeDefault(s.effect, "ix", DEFAULT_INTENSITY);
    s.custom1 = modeDefault(s.effect, "c1", DEFAULT_C1);
    s.custom2 = modeDefault(s.effect, "c2", DEFAULT_C2);
    s.custom3 = modeDefault(s.effect, "c3", DEFAULT_C3);
    s.check1 = modeDefault(s.effect, "o1", 0);
    s.check2 = modeDefault(s.effect, "o2", 0);
    s.check3 = modeDefault(s.effect, "o3", 0);
    s.palette = modeDefault(s.effect, "pal", 0);
}

const uint32_t *render(const Settings &s, int width, int height) {
    if (!segment) {
        NeoGammaWLEDMethod::calcGammaTable(2.2f);
        Segment::maxWidth = width;
        Segment::maxHeight = height;
        output = static_cast<uint32_t *>(allocate_buffer(width * height * sizeof(uint32_t), BFRALLOC_CLEAR));
        if (!output) return nullptr;
        segment = new Segment(0, width, 0, height);
        segment->refreshLightCapabilities();
        if (!segment->isActive()) {
            release();
            return nullptr;
        }
    }
    if (segment->mode != s.effect) segment->reverse = segment->mirror = segment->reverse_y = segment->mirror_y = false;
    segment->setMode(info(s.effect) ? s.effect : 0, true);  // also sets the mapping of strip effects
    segment->palette = s.palette < paletteCount() ? s.palette : 0;
    segment->speed = s.speed;
    segment->intensity = s.intensity;
    segment->custom1 = s.custom1;
    segment->custom2 = s.custom2;
    segment->custom3 = min<uint8_t>(s.custom3, 31);
    segment->check1 = s.check1;
    segment->check2 = s.check2;
    segment->check3 = s.check3;
    for (int i = 0; i < NUM_COLORS; i++) segment->colors[i] = s.colors[i];
    strip.render(*segment);
    strip.copyPixels(*segment, output);
    return output;
}

void release() {
    delete segment;
    segment = nullptr;
    free(output);
    output = nullptr;
}

}  // namespace WledFx
