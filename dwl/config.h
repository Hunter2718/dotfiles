#define CONFIG_PATH "${XDG_CONFIG_HOME:-$HOME/.config}/dwl/"
#define SCRIPTS_PATH CONFIG_PATH "scripts/"

/* Taken from https://github.com/djpohly/dwl/issues/466 */
#define COLOR(hex)                                                             \
  {((hex >> 24) & 0xFF) / 255.0f, ((hex >> 16) & 0xFF) / 255.0f,               \
   ((hex >> 8) & 0xFF) / 255.0f, (hex & 0xFF) / 255.0f}
/* appearance */
static const int sloppyfocus = 1; /* focus follows mouse */
static const int bypass_surface_visibility =
    0; /* 1 means idle inhibitors will disable idle tracking even if it's
          surface isn't visible  */
static const unsigned int borderpx = 2; /* border pixel of windows */
static const unsigned int snap = 32;    /* snap pixel */
static const float rootcolor[] = COLOR(0x1A1B26FF);
static const float bordercolor[] = COLOR(0x444B6AFF);
static const float focuscolor[] = COLOR(0x7DCFFFFF);
static const float urgentcolor[] = COLOR(0xF7768EFF);
static const float fullscreen_bg[] = {0.0f, 0.0f, 0.0f,
                                      1.0f}; /* You can also use glsl colors */

/* tagging - TAGCOUNT must be no greater than 31 */
#define TAGCOUNT (9)

/* logging */
static int log_level = WLR_ERROR;

static const Rule rules[] = {
    /* app_id             title       tags mask     isfloating   monitor */
    {NULL, "Picture-in-Picture", 0, 1, -1},
    //    {"Gimp_EXAMPLE", NULL, 0, 1,
    //     -1}, /* Start on currently visible tags floating, not tiled */
    //    {"firefox_EXAMPLE", NULL, 1 << 8, 0, -1}, /* Start on ONLY tag "9" */
    //    /* default/example rule: can be changed but cannot be eliminated; at
    //    least
    //       one rule must exist */
};

/* layout(s) */
static const Layout layouts[] = {
    /* symbol     arrange function */
    {"[]=", tile},
    //{"><>", NULL}, /* no layout function means floating behavior */
    {"[M]", monocle},
};

/* monitors */
/* (x=-1, y=-1) is reserved as an "autoconfigure" monitor position indicator
 * WARNING: negative values other than (-1, -1) cause problems with Xwayland
 * clients due to https://gitlab.freedesktop.org/xorg/xserver/-/issues/899 */
static const MonitorRule monrules[] = {
    /* name        mfact  nmaster scale layout       rotate/reflect x    y
     * example of a HiDPI laptop monitor:
     { "eDP-1",    0.5f,  1,      2,    &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL,
     -1,  -1 }, */
    {NULL, 0.50f, 1, 1, &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL, -1, -1},
    /* default monitor rule: can be changed but cannot be eliminated; at least
       one monitor rule must exist */
};

/* keyboard */
static const struct xkb_rule_names xkb_rules = {
    /* can specify fields: rules, model, layout, variant, options */
    /* example:
    .options = "ctrl:nocaps",
    */
    .options = NULL,
};

static const int repeat_rate = 35;
static const int repeat_delay = 200;

/* Trackpad */
static const int tap_to_click = 1;
static const int tap_and_drag = 1;
static const int drag_lock = 1;
static const int natural_scrolling = 0;
static const int disable_while_typing = 1;
static const int left_handed = 0;
static const int middle_button_emulation = 0;
/* You can choose between:
LIBINPUT_CONFIG_SCROLL_NO_SCROLL
LIBINPUT_CONFIG_SCROLL_2FG
LIBINPUT_CONFIG_SCROLL_EDGE
LIBINPUT_CONFIG_SCROLL_ON_BUTTON_DOWN
*/
static const enum libinput_config_scroll_method scroll_method =
    LIBINPUT_CONFIG_SCROLL_2FG;

/* You can choose between:
LIBINPUT_CONFIG_CLICK_METHOD_NONE
LIBINPUT_CONFIG_CLICK_METHOD_BUTTON_AREAS
LIBINPUT_CONFIG_CLICK_METHOD_CLICKFINGER
*/
static const enum libinput_config_click_method click_method =
    LIBINPUT_CONFIG_CLICK_METHOD_BUTTON_AREAS;

/* You can choose between:
LIBINPUT_CONFIG_SEND_EVENTS_ENABLED
LIBINPUT_CONFIG_SEND_EVENTS_DISABLED
LIBINPUT_CONFIG_SEND_EVENTS_DISABLED_ON_EXTERNAL_MOUSE
*/
static const uint32_t send_events_mode = LIBINPUT_CONFIG_SEND_EVENTS_ENABLED;

/* You can choose between:
LIBINPUT_CONFIG_ACCEL_PROFILE_FLAT
LIBINPUT_CONFIG_ACCEL_PROFILE_ADAPTIVE
*/
static const enum libinput_config_accel_profile accel_profile =
    LIBINPUT_CONFIG_ACCEL_PROFILE_ADAPTIVE;
static const double accel_speed = 0.0;

/* You can choose between:
LIBINPUT_CONFIG_TAP_MAP_LRM -- 1/2/3 finger tap maps to left/right/middle
LIBINPUT_CONFIG_TAP_MAP_LMR -- 1/2/3 finger tap maps to left/middle/right
*/
static const enum libinput_config_tap_button_map button_map =
    LIBINPUT_CONFIG_TAP_MAP_LRM;

/* If you want to use the windows key for MODKEY, use WLR_MODIFIER_LOGO */
#define MODKEY WLR_MODIFIER_LOGO
#define MOD_SHIFT WLR_MODIFIER_SHIFT
#define MOD_CTRL WLR_MODIFIER_CTRL
#define MOD_ALT WLR_MODIFIER_ALT

#define TAGKEYS(KEY, TAG)                                                      \
  {MODKEY, KEY, view, {.ui = 1 << TAG}},                                       \
      {MODKEY | MOD_CTRL, KEY, toggleview, {.ui = 1 << TAG}},                  \
      {MODKEY | MOD_SHIFT, KEY, tag, {.ui = 1 << TAG}}, {                      \
    MODKEY | MOD_CTRL | MOD_SHIFT, KEY, toggletag, { .ui = 1 << TAG }          \
  }

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd)                                                             \
  {                                                                            \
    .v = (const char *[]) { "env", "sh", "-c", cmd, NULL }                     \
  }

#define RUNSCRIPT(name) SHCMD("exec \"" SCRIPTS_PATH name "\"")

static const Key keys[] = {

    /* APPLICATIONS */

    {MODKEY, XKB_KEY_Return, spawn,
     SHCMD("foot -c \"" CONFIG_PATH "foot-config\"")},
    {MODKEY, XKB_KEY_space, spawn,
     SHCMD("fuzzel --config \"" CONFIG_PATH
           "fuzzel-config\" --placeholder=Apps")},

    /* SCRIPTS */

    {MODKEY, XKB_KEY_s, spawn, RUNSCRIPT("screenshot.sh")},

    {MODKEY, XKB_KEY_v, spawn, RUNSCRIPT("clipboard-history.sh")},

    {MODKEY, XKB_KEY_w, spawn, RUNSCRIPT("change-wallpaper.sh")},

    {MODKEY | MOD_CTRL, XKB_KEY_l, spawn,
     SHCMD("swaylock -C " CONFIG_PATH "swaylock-config")},

    /* AUDIO */

    {0, XKB_KEY_F1, spawn, SHCMD("wpctl set-mute @DEFAULT_AUDIO_SINK@ toggle")},

    {0, XKB_KEY_F2, spawn, SHCMD("wpctl set-volume @DEFAULT_AUDIO_SINK@ 2%-")},

    {0, XKB_KEY_F3, spawn,
     SHCMD("wpctl set-volume -l 1.0 @DEFAULT_AUDIO_SINK@ 2%+")},

    /* BRIGHTNESS */

    {0, XKB_KEY_F5, spawn, SHCMD("brightnessctl s 10%-")},

    {0, XKB_KEY_F6, spawn, SHCMD("brightnessctl s 10%+")},

    /* WINDOW FOCUS */

    {MODKEY, XKB_KEY_j, focusstack, {.i = +1}},
    {MODKEY, XKB_KEY_k, focusstack, {.i = -1}},

    /* WINDOW MANAGEMENT */

    {MODKEY, XKB_KEY_c, killclient, {0}},
    {MODKEY, XKB_KEY_f, togglefloating, {0}},
    {MODKEY | MOD_SHIFT, XKB_KEY_f, togglefullscreen, {0}},

    /* MASTER AREA */

    {MODKEY, XKB_KEY_i, incnmaster, {.i = +1}},
    {MODKEY, XKB_KEY_d, incnmaster, {.i = -1}},

    {MODKEY | MOD_CTRL, XKB_KEY_minus, setmfact, {.f = -0.05f}},
    {MODKEY | MOD_CTRL, XKB_KEY_equal, setmfact, {.f = +0.05f}},

    {MODKEY | MOD_SHIFT, XKB_KEY_Return, zoom, {0}},

    /* LAYOUTS */

    {MODKEY, XKB_KEY_t, setlayout, {.v = &layouts[0]}},
    {MODKEY, XKB_KEY_n, setlayout, {0}},

    /* MONITOR FOCUS */

    {MODKEY | MOD_ALT, XKB_KEY_h, focusmon, {.i = WLR_DIRECTION_LEFT}},
    {MODKEY | MOD_ALT, XKB_KEY_j, focusmon, {.i = WLR_DIRECTION_DOWN}},
    {MODKEY | MOD_ALT, XKB_KEY_k, focusmon, {.i = WLR_DIRECTION_UP}},
    {MODKEY | MOD_ALT, XKB_KEY_l, focusmon, {.i = WLR_DIRECTION_RIGHT}},

    /* MOVE WINDOW TO MONITOR */

    {MODKEY | MOD_ALT | MOD_SHIFT,
     XKB_KEY_h,
     tagmon,
     {.i = WLR_DIRECTION_LEFT}},
    {MODKEY | MOD_ALT | MOD_SHIFT,
     XKB_KEY_j,
     tagmon,
     {.i = WLR_DIRECTION_DOWN}},
    {MODKEY | MOD_ALT | MOD_SHIFT, XKB_KEY_k, tagmon, {.i = WLR_DIRECTION_UP}},
    {MODKEY | MOD_ALT | MOD_SHIFT,
     XKB_KEY_l,
     tagmon,
     {.i = WLR_DIRECTION_RIGHT}},

    /* TAGS */

    {MODKEY, XKB_KEY_Tab, view, {0}},
    {MODKEY, XKB_KEY_0, view, {.ui = ~0}},

    TAGKEYS(XKB_KEY_1, 0),
    TAGKEYS(XKB_KEY_2, 1),
    TAGKEYS(XKB_KEY_3, 2),
    TAGKEYS(XKB_KEY_4, 3),
    TAGKEYS(XKB_KEY_5, 4),
    TAGKEYS(XKB_KEY_6, 5),
    TAGKEYS(XKB_KEY_7, 6),
    TAGKEYS(XKB_KEY_8, 7),
    TAGKEYS(XKB_KEY_9, 8),

    /* SESSION */

    {MODKEY | MOD_SHIFT, XKB_KEY_q, quit, {0}},

    {MOD_CTRL | MOD_ALT, XKB_KEY_BackSpace, quit, {0}},

/* VIRTUAL TERMINALS -- KEEP THESE */

#define CHVT(n)                                                                \
  {                                                                            \
    MOD_CTRL | MOD_ALT, XKB_KEY_F##n, chvt, { .ui = (n) }                      \
  }

    CHVT(1),
    CHVT(2),
    CHVT(3),
    CHVT(4),
    CHVT(5),
    CHVT(6),
    CHVT(7),
    CHVT(8),
    CHVT(9),
    CHVT(10),
    CHVT(11),
    CHVT(12),
};

static const Button buttons[] = {
    {MODKEY, BTN_LEFT, moveresize, {.ui = CurMove}},
    {MODKEY | MOD_SHIFT, BTN_LEFT, moveresize, {.ui = CurResize}},
};

static const Axis axes[] = {
    /* example of volume control:
    { MODKEY, AxisUp,   spawn, SHCMD("volume-up_EXAMPLE") },
    { MODKEY, AxisDown, spawn, SHCMD("volume-down_EXAMPLE") }, */
    {0, 0, NULL, {0}},
    /* does nothing, but the array cannot be empty */
};
