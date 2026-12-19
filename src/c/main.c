// no name: the time, packaged plainly.
// Black Helvetica-style type on yellow, the logo on a black tab at the top,
// the product name in English and French, and the time where the net weight
// goes. Settings add the Simple Check badge, the starburst, a custom product
// name, or the song playing on the phone as the product.

#include <pebble.h>

// ---- Per-platform layout ---------------------------------------------------
// Each *_Y is where the top of a text box goes; the fonts carry their own
// space above the caps, so these are tuned from emulator screenshots.
// The product name wraps inside NAME_W, from NAME_Y down to NAME_BOTTOM.
// The badge goes wherever there is the most room once the text is laid out.

#if defined(PBL_PLATFORM_EMERY)          // Pebble Time 2, 200x228
  #define RES_TAB    RESOURCE_ID_FONT_TAB_20
  #define RES_NAME   RESOURCE_ID_FONT_NAME_24
  #define RES_SMALL  RESOURCE_ID_FONT_SMALL_16
  #define RES_TIME   RESOURCE_ID_FONT_TIME_54
  #define RES_UNIT   RESOURCE_ID_FONT_UNIT_24
  #define RES_CHECK  RESOURCE_ID_IMAGE_SIMPLE_CHECK_EMERY
  #define RES_CHECK_SMALL RESOURCE_ID_IMAGE_SIMPLE_CHECK_SMALL_EMERY
  #define RES_CHECK_TINY  RESOURCE_ID_IMAGE_SIMPLE_CHECK_TINY_EMERY
  #define TAB_CENTERED false
  #define TAB_X      10
  #define TAB_H      28
  #define TAB_PAD    9     // space either side of the logo inside the tab
  #define TAB_TEXT_Y 1
  #define TAB_REG_Y  6
  #define DATE_CENTERED 0   // top right, English over French
  #define DATE_RIGHT 194
  #define DATE_Y     0
  #define DATE_GAP   15
  #define NAME_X     12
  #define NAME_Y     34
  #define NAME_W     182
  #define NAME_BOTTOM 122
  #define TIME_BOTTOM 12
  #define TIME_H     58
  #define UNIT_DY    24    // unit box top, below time box top
  #define UNIT_GAP   5
  #define BURST_X    78
  #define BURST_Y    78
  #define BURST_R    112
  #define TEXT_INK   6     // blank rows above the letters in a text box
  #define TIME_INK   15    // the same for the time
  #define DATE_ABOVE 16    // date box top, above the time box top, when it sits there
#elif defined(PBL_PLATFORM_GABBRO)       // Pebble Round 2, 260x260
  #define RES_TAB    RESOURCE_ID_FONT_TAB_22
  #define RES_NAME   RESOURCE_ID_FONT_NAME_27
  #define RES_SMALL  RESOURCE_ID_FONT_SMALL_18
  #define RES_TIME   RESOURCE_ID_FONT_TIME_52
  #define RES_UNIT   RESOURCE_ID_FONT_UNIT_26
  #define RES_CHECK  RESOURCE_ID_IMAGE_SIMPLE_CHECK_GABBRO
  #define RES_CHECK_SMALL RESOURCE_ID_IMAGE_SIMPLE_CHECK_SMALL_GABBRO
  #define RES_CHECK_TINY  RESOURCE_ID_IMAGE_SIMPLE_CHECK_TINY_GABBRO
  #define TAB_CENTERED true   // a round screen has no corner, so it hangs from the top
  #define TAB_X      0
  #define TAB_H      32
  #define TAB_PAD    10
  #define TAB_TEXT_Y 3
  #define TAB_REG_Y  8
  #define DATE_CENTERED 1    // one line under the tab
  #define DATE_RIGHT 0
  #define DATE_Y     32
  #define DATE_GAP   0
  #define NAME_X     38
  #define NAME_Y     52
  #define NAME_W     188
  #define NAME_BOTTOM 136
  #define TIME_BOTTOM 28
  #define TIME_H     56
  #define UNIT_DY    22
  #define UNIT_GAP   5
  #define BURST_X    108
  #define BURST_Y    92
  #define BURST_R    122
  #define TEXT_INK   6     // blank rows above the letters in a text box
  #define TIME_INK   14    // the same for the time
  #define DATE_ABOVE 22    // date box top, above the time box top, when it sits there
#else                                    // Pebble 2 Duo, 144x168
  #define RES_TAB    RESOURCE_ID_FONT_TAB_14
  #define RES_NAME   RESOURCE_ID_FONT_NAME_18
  #define RES_SMALL  RESOURCE_ID_FONT_SMALL_13
  #define RES_TIME   RESOURCE_ID_FONT_TIME_40
  #define RES_UNIT   RESOURCE_ID_FONT_UNIT_18
  #define RES_CHECK  RESOURCE_ID_IMAGE_SIMPLE_CHECK_FLINT
  #define RES_CHECK_SMALL RESOURCE_ID_IMAGE_SIMPLE_CHECK_SMALL_FLINT
  #define RES_CHECK_TINY  RESOURCE_ID_IMAGE_SIMPLE_CHECK_TINY_FLINT
  #define TAB_CENTERED false
  #define TAB_X      4
  #define TAB_H      20
  #define TAB_PAD    5
  #define TAB_TEXT_Y 1
  #define TAB_REG_Y  3
  #define DATE_CENTERED 0
  #define DATE_RIGHT 140
  #define DATE_Y     0
  #define DATE_GAP   12
  #define NAME_X     8
  #define NAME_Y     23
  #define NAME_W     132
  #define NAME_BOTTOM 90
  #define TIME_BOTTOM 6
  #define TIME_H     44
  #define UNIT_DY    17
  #define UNIT_GAP   4
  #define BURST_X    54
  #define BURST_Y    56
  #define BURST_R    80
  #define TEXT_INK   4     // blank rows above the letters in a text box
  #define TIME_INK   9    // the same for the time
  #define DATE_ABOVE 17    // date box top, above the time box top, when it sits there
#endif

#define RES_REG    RESOURCE_ID_FONT_REG_10

// No Name yellow. The Pebble palette's pure yellow is the closest match.
#define BG_COLOR   PBL_IF_COLOR_ELSE(GColorYellow, GColorWhite)
#define INK_COLOR  GColorBlack

// Persist keys
#define PRODUCT_PKEY   1
#define CHECK_PKEY     2
#define STAR_PKEY      3
#define NO_FR_PKEY     4
#define CUSTOM_PKEY    5
#define CUSTOM_FR_PKEY 6
#define SONG_PKEY      7
#define DATE_LOW_PKEY  8

enum {
  PRODUCT_SMARTWATCH = 0,
  PRODUCT_PEBBLE = 1,
  PRODUCT_CUSTOM = 2,
  PRODUCT_COUNT,
  OLD_PRODUCT_SONG = 3,   // 1.3.0 had the song as a product; now it is a toggle
};

#define TEXT_MAX 96

static Window *s_window;
static Layer *s_canvas;
static GFont s_tab, s_reg, s_name, s_small, s_time, s_unit;
static GBitmap *s_check[3];   // big, smaller, smallest

static int s_product = PRODUCT_SMARTWATCH;
static bool s_show_check = true;
static bool s_show_star = false;
static bool s_hide_fr = false;
static bool s_song_override = false;   // the song replaces the product while music plays
static bool s_date_low = false;        // the date sits above the time, not at the top
static char s_custom[TEXT_MAX] = "";
static char s_custom_fr[TEXT_MAX] = "";

// Sent by the phone while the song plugin has something to say.
static char s_song_title[TEXT_MAX] = "";
static char s_song_artist[TEXT_MAX] = "";
static bool s_song_playing = false;

static char s_time_buf[8];
static char s_unit_buf[4];
static char s_date_en[16];
static char s_date_fr[16];
static char s_date_both[36];

static const char *const MONTHS_EN[] = {
  "Jan.", "Feb.", "Mar.", "Apr.", "May", "June",
  "July", "Aug.", "Sept.", "Oct.", "Nov.", "Dec."
};
static const char *const MONTHS_FR[] = {
  "janv.", "f\u00e9vr.", "mars", "avr.", "mai", "juin",
  "juil.", "ao\u00fbt", "sept.", "oct.", "nov.", "d\u00e9c."
};

static GSize text_size(const char *text, GFont font) {
  return graphics_text_layout_get_content_size(
      text, font, GRect(0, 0, 400, 200), GTextOverflowModeFill, GTextAlignmentLeft);
}

static void draw(GContext *ctx, const char *text, GFont font, int x, int y, int w, int h) {
  graphics_draw_text(ctx, text, font, GRect(x, y, w, h),
                     GTextOverflowModeFill, GTextAlignmentLeft, NULL);
}

static void draw_aligned(GContext *ctx, const char *text, GFont font, GRect box, GTextAlignment align) {
  graphics_draw_text(ctx, text, font, box, GTextOverflowModeFill, align, NULL);
}

// Draws text word-wrapped into a box no taller than max_h, ending in "..."
// if it does not fit, and returns the size it took.
static GSize draw_wrapped(GContext *ctx, const char *text, GFont font, int x, int y, int w, int max_h) {
  if (!text || !text[0] || max_h <= 0) return GSizeZero;
  GRect box = GRect(x, y, w, max_h);
  GSize sz = graphics_text_layout_get_content_size(
      text, font, box, GTextOverflowModeTrailingEllipsis, GTextAlignmentLeft);
  graphics_draw_text(ctx, text, font, box, GTextOverflowModeTrailingEllipsis,
                     GTextAlignmentLeft, NULL);
  return sz;
}

// ---- Free space, for the badge ---------------------------------------------
// Everything drawn on the face records its rectangle here; the badge then
// goes where it has the most room around it.

#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif
#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

#define MAX_OBSTACLES 10
static GRect s_obstacles[MAX_OBSTACLES];
static int s_obstacle_count;

static void add_obstacle(GRect r) {
  if (r.size.w > 0 && r.size.h > 0 && s_obstacle_count < MAX_OBSTACLES) {
    s_obstacles[s_obstacle_count++] = r;
  }
}

// A text box, minus the blank rows a font keeps above its letters.
static void add_text_obstacle(int x, int y, GSize size, int ink) {
  add_obstacle(GRect(x, y + ink, size.w, size.h - ink));
}

static int gap_between(GRect a, GRect b) {
  int dx = MAX(MAX(b.origin.x - (a.origin.x + a.size.w), a.origin.x - (b.origin.x + b.size.w)), 0);
  int dy = MAX(MAX(b.origin.y - (a.origin.y + a.size.h), a.origin.y - (b.origin.y + b.size.h)), 0);
  if (dx == 0 && dy == 0) {
    bool overlap = a.origin.x < b.origin.x + b.size.w && b.origin.x < a.origin.x + a.size.w &&
                   a.origin.y < b.origin.y + b.size.h && b.origin.y < a.origin.y + a.size.h;
    if (overlap) return -1;
  }
  return MAX(dx, dy);
}

static int isqrt(int n);

// Room between a spot and the screen's edge (the circle's, on a round watch).
static int edge_room(GRect r, GRect full) {
#if defined(PBL_ROUND)
  int cx = full.size.w / 2, cy = full.size.h / 2, radius = full.size.w / 2;
  int room = 1000;
  for (int i = 0; i < 4; i++) {
    // The badge's corners are mostly see-through, so measure from a little inside them.
    int x = r.origin.x + ((i & 1) ? r.size.w - r.size.w / 8 : r.size.w / 8) - cx;
    int y = r.origin.y + ((i & 2) ? r.size.h - r.size.h / 8 : r.size.h / 8) - cy;
    room = MIN(room, radius - isqrt(x * x + y * y));
  }
  return room;
#else
  return MIN(MIN(r.origin.x, r.origin.y),
             MIN(full.size.w - (r.origin.x + r.size.w), full.size.h - (r.origin.y + r.size.h)));
#endif
}

#define BADGE_MIN_GAP 3    // closest it may come to anything
#define BADGE_ENOUGH  12   // more room than this does not count for more

// Finds the spot for a badge of this size with the most room around it,
// leaning towards the middle of the space under the product name, a little
// right of centre. Returns false if it fits nowhere.
static bool find_badge_spot(GSize size, GRect full, int target_y, GPoint *out) {
  int best = -1000000;
  int target_x = full.size.w * 3 / 5;
  for (int y = 0; y + size.h <= full.size.h; y += 2) {
    for (int x = 0; x + size.w <= full.size.w; x += 2) {
      GRect r = GRect(x, y, size.w, size.h);
      int room = edge_room(r, full) + BADGE_MIN_GAP;   // the edge may come closer
      for (int i = 0; i < s_obstacle_count && room >= BADGE_MIN_GAP; i++) {
        int g = gap_between(r, s_obstacles[i]);
        room = MIN(room, g < 0 ? -1 : g);
      }
      if (room < BADGE_MIN_GAP) continue;
      int dx = x + size.w / 2 - target_x, dy = y + size.h / 2 - target_y;
      int score = MIN(room, BADGE_ENOUGH) * 1000 - (abs(dx) + 2 * abs(dy));
      if (score > best) { best = score; *out = GPoint(x, y); }
    }
  }
  return best > -1000000;
}

// The starburst on the packaging: a white glow behind the product name, set
// a little off centre, with uneven spiky rays, printed in halftone dots that
// shrink as it fades out well before the edges. On the black and white Duo
// the glow is left white and the rest gets a light grey dot pattern instead.

#define BURST_RAYS 44

static uint8_t s_ray_len[BURST_RAYS];   // 0..255, how far each ray reaches

// 4x4 clustered-dot screen: dots grow from the middle of each cell, like print.
static const uint8_t HALFTONE[4][4] = {
  { 12,  5,  6, 13 },
  {  4,  0,  1,  7 },
  { 11,  3,  2,  8 },
  { 15, 10,  9, 14 },
};

static void init_rays(void) {
  uint32_t seed = 0x5eed1978;
  for (int i = 0; i < BURST_RAYS; i++) {
    seed = seed * 1103515245 + 12345;
    s_ray_len[i] = 70 + ((seed >> 16) % 186);
  }
}

static int isqrt(int n) {
  int x = n, y = (x + 1) / 2;
  while (y < x) { x = y; y = (x + n / x) / 2; }
  return x;
}

// How white the burst is at a pixel, 0..16 (16 = solid white).
static int burst_level(int x, int y) {
  int dx = x - BURST_X, dy = y - BURST_Y;
  int r = isqrt(dx * dx + dy * dy);
  if (r >= BURST_R) return 0;

  // Which ray, and how close to its spine (0 at the edge, 256 on the spine).
  int pos = (int)((atan2_lookup(dy, dx) * (int32_t)BURST_RAYS));   // ray index in the top 16 bits
  int ray = (pos >> 16) % BURST_RAYS;
  int f = (pos & 0xFFFF) >> 8;                     // 0..255 across the ray
  int spine = 256 - abs(2 * f - 256);              // 0..256
  int spike = (spine * spine / 256) * spine / 256; // narrow, pointed
  // The glow reaches half the radius everywhere, the rays the rest.
  int reach = BURST_R * (128 + spike * s_ray_len[ray] / 256 * 128 / 256) / 256;
  if (r >= reach) return 0;

  // Solid in the core, thinning out to nothing at the tip.
  int level = 16 * 3 * (reach - r) / reach;
  return level > 16 ? 16 : level;
}

static void draw_starburst(GContext *ctx, GRect full) {
  GBitmap *fb = graphics_capture_frame_buffer(ctx);
  if (!fb) return;
  for (int y = 0; y < full.size.h; y++) {
    GBitmapDataRowInfo row = gbitmap_get_data_row_info(fb, y);
    for (int x = row.min_x; x <= row.max_x; x++) {
      bool white = burst_level(x, y) > HALFTONE[y & 3][x & 3];
#if defined(PBL_COLOR)
      if (white) row.data[x] = GColorWhite.argb;
#else
      // The "yellow": a light grey of one dot in four.
      bool dot = !(y & 1) && !(x & 1);
      if (dot && !white) row.data[x >> 3] &= ~(1 << (x & 7));
#endif
    }
  }
  graphics_release_frame_buffer(ctx, fb);
}

// The logo: white type on a black tab hanging from the top edge.
static void draw_logo_tab(GContext *ctx, GRect full) {
  GSize logo = text_size("no name", s_tab);
  GSize reg = text_size("\u00ae", s_reg);
  int tab_w = TAB_PAD + logo.w + 1 + reg.w + TAB_PAD;
  int tab_x = TAB_CENTERED ? (full.size.w - tab_w) / 2 : TAB_X;

  graphics_context_set_fill_color(ctx, GColorBlack);
  graphics_fill_rect(ctx, GRect(tab_x, 0, tab_w, TAB_H), TAB_H / 3, GCornersBottom);
  add_obstacle(GRect(tab_x, 0, tab_w, TAB_H));

  graphics_context_set_text_color(ctx, GColorWhite);
  draw(ctx, "no name", s_tab, tab_x + TAB_PAD, TAB_TEXT_Y, logo.w + 4, TAB_H);
  draw(ctx, "\u00ae", s_reg, tab_x + TAB_PAD + logo.w + 1, TAB_REG_Y, reg.w + 4, TAB_H);
}

static void draw_date(GContext *ctx, GRect full, int time_y) {
  const char *both = s_hide_fr ? s_date_en : s_date_both;
  if (s_date_low) {
    // Above the time, as one line, like the descriptor on the packaging.
    int y = time_y - DATE_ABOVE;
    draw(ctx, both, s_small, NAME_X, y, full.size.w, 30);
    add_text_obstacle(NAME_X, y, text_size(both, s_small), TEXT_INK);
    return;
  }
#if DATE_CENTERED
  draw_aligned(ctx, both, s_small, GRect(0, DATE_Y, full.size.w, 30), GTextAlignmentCenter);
  GSize sz = text_size(both, s_small);
  add_text_obstacle((full.size.w - sz.w) / 2, DATE_Y, sz, TEXT_INK);
#else
  draw_aligned(ctx, s_date_en, s_small, GRect(0, DATE_Y, DATE_RIGHT, 30), GTextAlignmentRight);
  GSize en = text_size(s_date_en, s_small);
  add_text_obstacle(DATE_RIGHT - en.w, DATE_Y, en, TEXT_INK);
  if (!s_hide_fr) {
    draw_aligned(ctx, s_date_fr, s_small, GRect(0, DATE_Y + DATE_GAP, DATE_RIGHT, 30),
                 GTextAlignmentRight);
    GSize fr = text_size(s_date_fr, s_small);
    add_text_obstacle(DATE_RIGHT - fr.w, DATE_Y + DATE_GAP, fr, TEXT_INK);
  }
#endif
}

// The product name: English, then French under it, both wrapping. While
// music plays and the song toggle is on, it is the song's title instead, with
// the artist under it in small type. Returns where the name ends.
static int draw_product(GContext *ctx, int bottom) {
  const char *en = "Smartwatch", *fr = "Montre intelligente";
  GFont fr_font = s_name;

  if (s_product == PRODUCT_PEBBLE) {
    en = "Pebble"; fr = "Galet";
  } else if (s_product == PRODUCT_CUSTOM && s_custom[0]) {
    en = s_custom; fr = s_custom_fr;
  }
  if (s_hide_fr) fr = NULL;
  if (s_song_override && s_song_playing && s_song_title[0]) {
    en = s_song_title; fr = s_song_artist; fr_font = s_small;
  }
  bool small_second = fr_font == s_small;

  int y = NAME_Y;
  int room = bottom - NAME_Y;
  // Leave the second part at least one line, as long as there is one.
  int fr_line = fr && fr[0] ? (small_second ? 20 : room / 3) : 0;
  GSize sz = draw_wrapped(ctx, en, s_name, NAME_X, y, NAME_W, room - fr_line);
  add_text_obstacle(NAME_X, y, sz, TEXT_INK);
  y += sz.h;
  if (fr && fr[0]) {
    y += small_second ? 2 : -2;
    sz = draw_wrapped(ctx, fr, fr_font, NAME_X, y, NAME_W, bottom - y);
    add_text_obstacle(NAME_X, y, sz, TEXT_INK / 2);
    y += sz.h;
  }
  return y;
}

static void draw_badge(GContext *ctx, GRect full, int name_end, int time_top) {
  int target_y = (name_end + time_top) / 2;
  for (int i = 0; i < (int)ARRAY_LENGTH(s_check); i++) {
    if (!s_check[i]) continue;
    GSize size = gbitmap_get_bounds(s_check[i]).size;
    GPoint at;
    if (find_badge_spot(size, full, target_y, &at)) {
      graphics_context_set_compositing_mode(ctx, GCompOpSet);
      graphics_draw_bitmap_in_rect(ctx, s_check[i], GRect(at.x, at.y, size.w, size.h));
      return;
    }
  }
  // Nowhere to put it without crowding the text: leave it off.
}

static void canvas_update(Layer *layer, GContext *ctx) {
  GRect full = layer_get_bounds(layer);
  GRect area = layer_get_unobstructed_bounds(layer);
  int w = full.size.w;

  graphics_context_set_fill_color(ctx, BG_COLOR);
  graphics_fill_rect(ctx, full, 0, GCornerNone);
  if (s_show_star) {
    draw_starburst(ctx, full);
  }

  s_obstacle_count = 0;
  draw_logo_tab(ctx, full);

  // When a peek covers the bottom of the screen, everything but the logo
  // and the time gives way so the time stays readable.
  bool obstructed = area.size.h < full.size.h;
  int time_y = area.origin.y + area.size.h - TIME_BOTTOM - TIME_H;

  // The time sits where the net weight goes, its am/pm set like the unit.
  graphics_context_set_text_color(ctx, INK_COLOR);
  GSize t = text_size(s_time_buf, s_time);
  draw(ctx, s_time_buf, s_time, NAME_X, time_y, w, TIME_H + 10);
  int time_w = t.w;
  if (s_unit_buf[0]) {
    draw(ctx, s_unit_buf, s_unit, NAME_X + t.w + UNIT_GAP, time_y + UNIT_DY, 60, 40);
    time_w += UNIT_GAP + text_size(s_unit_buf, s_unit).w;
  }
  add_obstacle(GRect(NAME_X, time_y + TIME_INK, time_w, t.h - TIME_INK));

  if (obstructed) {
    if (!s_date_low) draw_date(ctx, full, time_y);
    return;
  }

  draw_date(ctx, full, time_y);
  int bottom = s_date_low ? MIN(NAME_BOTTOM, time_y - DATE_ABOVE) : NAME_BOTTOM;
  int name_end = draw_product(ctx, bottom);
  if (s_show_check) {
    draw_badge(ctx, full, name_end, time_y + TIME_INK);
  }
}

static void update_time(struct tm *t) {
  if (clock_is_24h_style()) {
    strftime(s_time_buf, sizeof(s_time_buf), "%H:%M", t);
    s_unit_buf[0] = '\0';
  } else {
    int h = t->tm_hour % 12;
    if (h == 0) h = 12;
    snprintf(s_time_buf, sizeof(s_time_buf), "%d:%02d", h, t->tm_min);
    strcpy(s_unit_buf, t->tm_hour < 12 ? "am" : "pm");
  }
  snprintf(s_date_en, sizeof(s_date_en), "%s %d", MONTHS_EN[t->tm_mon], t->tm_mday);
  snprintf(s_date_fr, sizeof(s_date_fr), "%d %s", t->tm_mday, MONTHS_FR[t->tm_mon]);
  snprintf(s_date_both, sizeof(s_date_both), "%s \u00b7 %s", s_date_en, s_date_fr);
  layer_mark_dirty(s_canvas);
}

static void tick_handler(struct tm *t, TimeUnits changed) {
  update_time(t);
}

static void unobstructed_change(AnimationProgress progress, void *context) {
  layer_mark_dirty(s_canvas);
}

// ---- Settings and song -----------------------------------------------------

static int tuple_int(const Tuple *t) {
  // Clay sends selects as strings and toggles as numbers.
  if (t->type == TUPLE_CSTRING) return atoi(t->value->cstring);
  return t->value->int32;
}

// Copies a string, cutting it short on a whole UTF-8 character if it is long.
static void copy_text(char *dst, const char *src, size_t size) {
  strncpy(dst, src, size - 1);
  dst[size - 1] = '\0';
  size_t n = strlen(dst);
  if (n == size - 1) {
    while (n > 0 && ((uint8_t)dst[n - 1] & 0xC0) == 0x80) n--;   // continuation bytes
    if (n > 0 && ((uint8_t)dst[n - 1] & 0x80)) n--;              // the lead byte
    dst[n] = '\0';
  }
}

static bool read_text(DictionaryIterator *iter, uint32_t key, char *dst, size_t size) {
  const Tuple *t = dict_find(iter, key);
  if (!t) return false;
  if (t->type == TUPLE_CSTRING) copy_text(dst, t->value->cstring, size);
  else dst[0] = '\0';
  return true;
}

static void inbox_received(DictionaryIterator *iter, void *context) {
  const Tuple *t;
  if ((t = dict_find(iter, MESSAGE_KEY_Product))) {
    int p = tuple_int(t);
    if (p >= 0 && p < PRODUCT_COUNT) s_product = p;
    persist_write_int(PRODUCT_PKEY, s_product);
  }
  if ((t = dict_find(iter, MESSAGE_KEY_SimpleCheck))) {
    s_show_check = tuple_int(t) != 0;
    persist_write_bool(CHECK_PKEY, s_show_check);
  }
  if ((t = dict_find(iter, MESSAGE_KEY_Starburst))) {
    s_show_star = tuple_int(t) != 0;
    persist_write_bool(STAR_PKEY, s_show_star);
  }
  if ((t = dict_find(iter, MESSAGE_KEY_HideFrench))) {
    s_hide_fr = tuple_int(t) != 0;
    persist_write_bool(NO_FR_PKEY, s_hide_fr);
  }
  if (read_text(iter, MESSAGE_KEY_CustomName, s_custom, sizeof(s_custom))) {
    persist_write_string(CUSTOM_PKEY, s_custom);
  }
  if (read_text(iter, MESSAGE_KEY_CustomNameFr, s_custom_fr, sizeof(s_custom_fr))) {
    persist_write_string(CUSTOM_FR_PKEY, s_custom_fr);
  }
  if ((t = dict_find(iter, MESSAGE_KEY_SongOverride))) {
    s_song_override = tuple_int(t) != 0;
    persist_write_bool(SONG_PKEY, s_song_override);
  }
  if ((t = dict_find(iter, MESSAGE_KEY_DateAboveTime))) {
    s_date_low = tuple_int(t) != 0;
    persist_write_bool(DATE_LOW_PKEY, s_date_low);
  }
  read_text(iter, MESSAGE_KEY_SongTitle, s_song_title, sizeof(s_song_title));
  read_text(iter, MESSAGE_KEY_SongArtist, s_song_artist, sizeof(s_song_artist));
  if ((t = dict_find(iter, MESSAGE_KEY_SongPlaying))) {
    s_song_playing = tuple_int(t) != 0;
  }
  layer_mark_dirty(s_canvas);
}

static void load_settings(void) {
  if (persist_exists(PRODUCT_PKEY)) {
    int p = persist_read_int(PRODUCT_PKEY);
    if (p == OLD_PRODUCT_SONG) {
      s_song_override = true;
    } else if (p >= 0 && p < PRODUCT_COUNT) {
      s_product = p;
    }
  }
  if (persist_exists(CHECK_PKEY)) s_show_check = persist_read_bool(CHECK_PKEY);
  if (persist_exists(STAR_PKEY)) s_show_star = persist_read_bool(STAR_PKEY);
  if (persist_exists(SONG_PKEY)) s_song_override = persist_read_bool(SONG_PKEY);
  if (persist_exists(DATE_LOW_PKEY)) s_date_low = persist_read_bool(DATE_LOW_PKEY);
  if (persist_exists(NO_FR_PKEY)) s_hide_fr = persist_read_bool(NO_FR_PKEY);
  if (persist_exists(CUSTOM_PKEY)) persist_read_string(CUSTOM_PKEY, s_custom, sizeof(s_custom));
  if (persist_exists(CUSTOM_FR_PKEY)) {
    persist_read_string(CUSTOM_FR_PKEY, s_custom_fr, sizeof(s_custom_fr));
  }
}

// ---- App -------------------------------------------------------------------

static void window_load(Window *window) {
  Layer *root = window_get_root_layer(window);
  s_canvas = layer_create(layer_get_bounds(root));
  layer_set_update_proc(s_canvas, canvas_update);
  layer_add_child(root, s_canvas);

  UnobstructedAreaHandlers handlers = { .change = unobstructed_change };
  unobstructed_area_service_subscribe(handlers, NULL);
}

static void window_unload(Window *window) {
  unobstructed_area_service_unsubscribe();
  layer_destroy(s_canvas);
}

static void init(void) {
  load_settings();
  init_rays();

  s_tab   = fonts_load_custom_font(resource_get_handle(RES_TAB));
  s_reg   = fonts_load_custom_font(resource_get_handle(RES_REG));
  s_name  = fonts_load_custom_font(resource_get_handle(RES_NAME));
  s_small = fonts_load_custom_font(resource_get_handle(RES_SMALL));
  s_time  = fonts_load_custom_font(resource_get_handle(RES_TIME));
  s_unit  = fonts_load_custom_font(resource_get_handle(RES_UNIT));
  s_check[0] = gbitmap_create_with_resource(RES_CHECK);
  s_check[1] = gbitmap_create_with_resource(RES_CHECK_SMALL);
  s_check[2] = gbitmap_create_with_resource(RES_CHECK_TINY);

  s_window = window_create();
  window_set_background_color(s_window, BG_COLOR);
  window_set_window_handlers(s_window, (WindowHandlers) {
    .load = window_load,
    .unload = window_unload,
  });
  window_stack_push(s_window, true);

  time_t now = time(NULL);
  update_time(localtime(&now));
  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);

  app_message_register_inbox_received(inbox_received);
  app_message_open(1024, 64);
}

static void deinit(void) {
  tick_timer_service_unsubscribe();
  window_destroy(s_window);
  for (int i = 0; i < (int)ARRAY_LENGTH(s_check); i++) gbitmap_destroy(s_check[i]);
  fonts_unload_custom_font(s_tab);
  fonts_unload_custom_font(s_reg);
  fonts_unload_custom_font(s_name);
  fonts_unload_custom_font(s_small);
  fonts_unload_custom_font(s_time);
  fonts_unload_custom_font(s_unit);
}

int main(void) {
  init();
  app_event_loop();
  deinit();
}
