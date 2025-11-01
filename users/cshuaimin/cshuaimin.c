#include QMK_KEYBOARD_H

enum layers {
  GALLIUM,
  SYM,
  NAV,
  WIN,
  MOUSE,
  GAME,
};

#define ST SFT_T
#define CT CTL_T
#define AT ALT_T
#define GT GUI_T

enum {
  // Short names for thumb keys.
  NAV_SPC = LT(NAV, KC_SPC),
  SYM_ENT = LT(SYM, KC_ENT),
  BS_WIN = LT(WIN, KC_BSPC),

  // MT with a non-basic tapping key; the tap behavior is handled in
  // process_record_user(). CT_COPY/AT_PSTE/GT_CUT are used in the NAV layer;
  // ST_GUN is used in the GAME layer (hold = Shift, tap = toggle weapon 1/2).
  CT_COPY = CT(KC_0),
  AT_PSTE = AT(KC_0),
  GT_CUT = GT(KC_0),
  ST_GUN = ST(KC_0),

  // Custom keycodes
  CTL_TAB = SAFE_RANGE,
  ALT_TAB,
  OVER,
  NLB, // new line below, like vim o
  NLA, // new line above, like vim O
  IME, // Switch input method; may add a space before the next text key.

  HOST,    // 127.0.0.1
  GATEWAY, // 192.168.1.1
  DNS,     // 8.8.8.8
  ZEROS,   // 0.0.0.0
  NETMASK, // 255.255.255.0
  FENCE,   // Markdown code fence
};

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
//        ┌───────┬───────┬───────┬───────┬───────┬───────┐   ┌───────┬───────┬───────┬───────┬───────┬───────┐
//        │  ESC  │   4   │   3   │   2   │   1   │   9   │   │   0   │   5   │   6   │   7   │   8   │   .   │
//        ├───────┼───────┼───────┼───────┼───────┼───────┤   ├───────┼───────┼───────┼───────┼───────┼───────┤
//        │  IME  │   B   │   L   │   D   │   C   │   V   │   │   J   │   Y   │   O   │   U   │   _   │   [   │
//        ├───────┼───────┼───────┼───────┼───────┼───────┤   ├───────┼───────┼───────┼───────┼───────┼───────┤
//        │CW_TOGG│ ST(N) │ GT(R) │ AT(T) │ CT(S) │   G   │   │   P   │ CT(H) │ AT(A) │ GT(E) │ ST(I) │   ]   │
//        ├───────┼───────┼───────┼───────┼───────┼───────┤   ├───────┼───────┼───────┼───────┼───────┼───────┤
//        │LGUI(O)│   X   │   Q   │   M   │   W   │   Z   │   │   K   │   F   │   ,   │   .   │   /   │       │
//        └───────┴───────┼───────┼───────┼───────┴───────┘   └───────┴───────┼───────┼───────┼───────┴───────┘
//                        │G(LEFT)│G(RGHT)│                                   │   [   │   ]   │
//                        └───────┴───────┼───────┬───────┐   ┌───────┬───────┼───────┴───────┘
//                                        │NAV_SPC│BS_WIN │   │OS_LSFT│SYM_ENT│
//                                        ├───────┼───────┤   ├───────┼───────┤
//                                        │ VOLU  │  TAB  │   │  ESC  │       │
//                                        ├───────┼───────┤   ├───────┼───────┤
//                                        │ VOLD  │       │   │       │       │
//                                        └───────┴───────┘   └───────┴───────┘
[GALLIUM] = LAYOUT_LR(
      KC_ESC , KC_4  , KC_3  , KC_2  , KC_1  , KC_9  ,     KC_0  , KC_5  , KC_6  , KC_7  , KC_8  , KC_DOT,
       IME  , KC_B  , KC_L  , KC_D  , KC_C  , KC_V  ,     KC_J  , KC_Y  , KC_O  , KC_U  , KC_UNDS , KC_LBRC,
      CW_TOGG , ST(KC_N) , GT(KC_R) , AT(KC_T) , CT(KC_S) , KC_G  ,     KC_P  , CT(KC_H) , AT(KC_A) , GT(KC_E) , ST(KC_I) , KC_RBRC,
      LGUI(KC_O) , KC_X  , KC_Q  , KC_M  , KC_W  , KC_Z  ,     KC_K  , KC_F  , KC_COMM , KC_DOT , KC_SLSH , _______,
                      G(KC_LEFT) , G(KC_RIGHT) ,                                     KC_LBRC , KC_RBRC                ,
                                      NAV_SPC , BS_WIN ,     OS_LSFT , SYM_ENT                                ,
                                      KC_VOLU , KC_TAB ,     KC_ESC , _______                                ,
                                      KC_VOLD , _______ ,     _______ , _______
),

//        ┌───────┬───────┬───────┬───────┬───────┬───────┐   ┌───────┬───────┬───────┬───────┬───────┬───────┐
//        │  F11  │  F4   │  F3   │  F2   │  F1   │  F9   │   │  F10  │  F5   │  F6   │  F7   │  F8   │  F12  │
//        ├───────┼───────┼───────┼───────┼───────┼───────┤   ├───────┼───────┼───────┼───────┼───────┼───────┤
//        │       │   !   │   <   │   >   │   -   │   &   │   │   ^   │   {   │   }   │   $   │       │       │
//        ├───────┼───────┼───────┼───────┼───────┼───────┤   ├───────┼───────┼───────┼───────┼───────┼───────┤
//        │       │   ~   │   *   │   /   │   =   │   |   │   │   #   │   (   │   )   │   ;   │   ?   │       │
//        ├───────┼───────┼───────┼───────┼───────┼───────┤   ├───────┼───────┼───────┼───────┼───────┼───────┤
//        │       │   `   │   +   │   "   │   '   │   %   │   │   @   │   :   │   \   │       │       │       │
//        └───────┴───────┼───────┼───────┼───────┴───────┘   └───────┴───────┼───────┼───────┼───────┴───────┘
//                        │       │       │                                   │       │       │
//                        └───────┴───────┼───────┬───────┐   ┌───────┬───────┼───────┴───────┘
//                                        │       │       │   │       │       │
//                                        ├───────┼───────┤   ├───────┼───────┤
//                                        │       │       │   │       │       │
//                                        ├───────┼───────┤   ├───────┼───────┤
//                                        │       │       │   │       │       │
//                                        └───────┴───────┘   └───────┴───────┘
[SYM] = LAYOUT_LR(
      KC_F11 , KC_F4 , KC_F3 , KC_F2 , KC_F1 , KC_F9 ,     KC_F10 , KC_F5 , KC_F6 , KC_F7 , KC_F8 , KC_F12,
      _______ , KC_EXLM , KC_LT , KC_GT , KC_MINS , KC_AMPR ,     KC_CIRC , KC_LCBR , KC_RCBR , KC_DLR , _______ , _______,
      _______ , KC_TILD , KC_ASTR , KC_SLSH , KC_EQL , KC_PIPE ,     KC_HASH , KC_LPRN , KC_RPRN , KC_SCLN , KC_QUES , _______,
      _______ , KC_GRV , KC_PLUS , KC_DQT , KC_QUOT , KC_PERC ,     KC_AT , KC_COLN , KC_BSLS , _______ , _______ , _______,
                      _______ , _______ ,                                     _______ , _______                ,
                                      _______ , _______ ,     _______ , _______                                ,
                                      _______ , _______ ,     _______ , _______                                ,
                                      _______ , _______ ,     _______ , _______
),

//        ┌───────┬───────┬───────┬───────┬───────┬───────┐   ┌───────┬───────┬───────┬───────┬───────┬───────┐
//        │       │       │       │       │       │       │   │       │       │       │       │       │ GAME  │
//        ├───────┼───────┼───────┼───────┼───────┼───────┤   ├───────┼───────┼───────┼───────┼───────┼───────┤
//        │       │       │       │       │       │       │   │ PGUP  │ HOME  │  UP   │  END  │       │       │
//        ├───────┼───────┼───────┼───────┼───────┼───────┤   ├───────┼───────┼───────┼───────┼───────┼───────┤
//        │       │       │GT_CUT │AT_PSTE│CT_COPY│       │   │ PGDN  │ LEFT  │ DOWN  │ RGHT  │  DEL  │RM_TOGG│
//        ├───────┼───────┼───────┼───────┼───────┼───────┤   ├───────┼───────┼───────┼───────┼───────┼───────┤
//        │       │       │       │ G(V)  │       │       │   │       │SELWBAK│SELLINE│SELWORD│       │RM_NEXT│
//        └───────┴───────┼───────┼───────┼───────┴───────┘   └───────┴───────┼───────┼───────┼───────┴───────┘
//                        │       │       │                                   │       │       │
//                        └───────┴───────┼───────┬───────┐   ┌───────┬───────┼───────┴───────┘
//                                        │       │       │   │       │       │
//                                        ├───────┼───────┤   ├───────┼───────┤
//                                        │       │       │   │       │       │
//                                        ├───────┼───────┤   ├───────┼───────┤
//                                        │       │       │   │       │       │
//                                        └───────┴───────┘   └───────┴───────┘
[NAV] = LAYOUT_LR(
      _______ , _______ , _______ , _______ , _______ , _______ ,     _______ , _______ , _______ , _______ , _______ , TG(GAME),
      _______ , _______ , _______ , _______ , _______ , _______ ,     KC_PGUP , KC_HOME , KC_UP , KC_END , _______ , _______,
      _______ , _______ , GT_CUT , AT_PSTE , CT_COPY , _______ ,     KC_PGDN , KC_LEFT , KC_DOWN , KC_RGHT , KC_DEL , RM_TOGG,
      _______ , _______ , _______ , G(KC_V) , _______ , _______ ,     _______ , SELWBAK , SELLINE , SELWORD , _______ , RM_NEXT,
                      _______ , _______ ,                                     _______ , _______                ,
                                      _______ , _______ ,     _______ , _______                                ,
                                      _______ , _______ ,     _______ , _______                                ,
                                      _______ , _______ ,     _______ , _______
),

//        ┌───────┬───────┬───────┬───────┬───────┬───────┐   ┌───────┬───────┬───────┬───────┬───────┬───────┐
//        │       │       │       │       │       │       │   │ ZEROS │NETMASK│       │       │  DNS  │QK_BOOT│
//        ├───────┼───────┼───────┼───────┼───────┼───────┤   ├───────┼───────┼───────┼───────┼───────┼───────┤
//        │       │       │C(PSCR)│A(PSCR)│ PSCR  │       │   │       │       │  NLA  │       │       │       │
//        ├───────┼───────┼───────┼───────┼───────┼───────┤   ├───────┼───────┼───────┼───────┼───────┼───────┤
//        │       │       │ OVER  │ALT_TAB│CTL_TAB│       │   │       │ HOST  │  NLB  │GATEWAY│       │       │
//        ├───────┼───────┼───────┼───────┼───────┼───────┤   ├───────┼───────┼───────┼───────┼───────┼───────┤
//        │       │       │ G(Q)  │       │ C(W)  │       │   │       │ FENCE │       │       │       │       │
//        └───────┴───────┼───────┼───────┼───────┴───────┘   └───────┴───────┼───────┼───────┼───────┴───────┘
//                        │       │       │                                   │       │       │
//                        └───────┴───────┼───────┬───────┐   ┌───────┬───────┼───────┴───────┘
//                                        │       │       │   │       │       │
//                                        ├───────┼───────┤   ├───────┼───────┤
//                                        │       │       │   │       │       │
//                                        ├───────┼───────┤   ├───────┼───────┤
//                                        │       │       │   │       │       │
//                                        └───────┴───────┘   └───────┴───────┘
[WIN] = LAYOUT_LR(
      _______ , _______ , _______ , _______ , _______ , _______ ,     ZEROS , NETMASK , _______ , _______ ,  DNS  , QK_BOOT,
      _______ , _______ , C(KC_PSCR) , A(KC_PSCR) , KC_PSCR , _______ ,     _______ , _______ ,  NLA  , _______ , _______ , _______,
      _______ , _______ , OVER  , ALT_TAB , CTL_TAB , _______ ,     _______ , HOST  ,  NLB  , GATEWAY , _______ , _______,
      _______ , _______ , G(KC_Q) , _______ , C(KC_W) , _______ ,     _______ , FENCE , _______ , _______ , _______ , _______,
                      _______ , _______ ,                                     _______ , _______                ,
                                      _______ , _______ ,     _______ , _______                                ,
                                      _______ , _______ ,     _______ , _______                                ,
                                      _______ , _______ ,     _______ , _______
),

//        ┌───────┬───────┬───────┬───────┬───────┬───────┐   ┌───────┬───────┬───────┬───────┬───────┬───────┐
//        │       │       │       │       │       │       │   │       │       │       │       │       │       │
//        ├───────┼───────┼───────┼───────┼───────┼───────┤   ├───────┼───────┼───────┼───────┼───────┼───────┤
//        │       │       │       │       │       │       │   │       │       │       │       │       │       │
//        ├───────┼───────┼───────┼───────┼───────┼───────┤   ├───────┼───────┼───────┼───────┼───────┼───────┤
//        │       │       │MS_BTN3│MS_BTN2│MS_BTN1│       │   │       │       │       │       │       │       │
//        ├───────┼───────┼───────┼───────┼───────┼───────┤   ├───────┼───────┼───────┼───────┼───────┼───────┤
//        │       │       │       │       │       │       │   │       │       │       │       │       │       │
//        └───────┴───────┼───────┼───────┼───────┴───────┘   └───────┴───────┼───────┼───────┼───────┴───────┘
//                        │       │       │                                   │       │       │
//                        └───────┴───────┼───────┬───────┐   ┌───────┬───────┼───────┴───────┘
//                                        │       │       │   │       │       │
//                                        ├───────┼───────┤   ├───────┼───────┤
//                                        │       │       │   │       │       │
//                                        ├───────┼───────┤   ├───────┼───────┤
//                                        │       │       │   │       │       │
//                                        └───────┴───────┘   └───────┴───────┘
[MOUSE] = LAYOUT_LR(
      _______ , _______ , _______ , _______ , _______ , _______ ,     _______ , _______ , _______ , _______ , _______ , _______,
      _______ , _______ , _______ , _______ , _______ , _______ ,     _______ , _______ , _______ , _______ , _______ , _______,
      _______ , _______ , MS_BTN3 , MS_BTN2 , MS_BTN1 , _______ ,     _______ , _______ , _______ , _______ , _______ , _______,
      _______ , _______ , _______ , _______ , _______ , _______ ,     _______ , _______ , _______ , _______ , _______ , _______,
                      _______ , _______ ,                                     _______ , _______                ,
                                      _______ , _______ ,     _______ , _______                                ,
                                      _______ , _______ ,     _______ , _______                                ,
                                      _______ , _______ ,     _______ , _______
),

//        ┌───────┬───────┬───────┬───────┬───────┬───────┐   ┌───────┬───────┬───────┬───────┬───────┬───────┐
//        │       │       │       │       │       │       │   │       │       │       │       │       │ GAME  │
//        ├───────┼───────┼───────┼───────┼───────┼───────┤   ├───────┼───────┼───────┼───────┼───────┼───────┤
//        │   Y   │   T   │   Q   │   W   │   E   │   R   │   │       │       │       │       │       │       │
//        ├───────┼───────┼───────┼───────┼───────┼───────┤   ├───────┼───────┼───────┼───────┼───────┼───────┤
//        │ BSPC  │ST_GUN │   A   │   S   │   D   │   F   │   │       │       │       │       │       │       │
//        ├───────┼───────┼───────┼───────┼───────┼───────┤   ├───────┼───────┼───────┼───────┼───────┼───────┤
//        │       │   X   │   Z   │   V   │   C   │   G   │   │       │       │       │       │       │       │
//        └───────┴───────┼───────┼───────┼───────┴───────┘   └───────┴───────┼───────┼───────┼───────┴───────┘
//                        │   [   │   ]   │                                   │       │       │
//                        └───────┴───────┼───────┬───────┐   ┌───────┬───────┼───────┴───────┘
//                                        │  SPC  │AT(TAB)│   │       │       │
//                                        ├───────┼───────┤   ├───────┼───────┤
//                                        │       │   M   │   │       │       │
//                                        ├───────┼───────┤   ├───────┼───────┤
//                                        │       │       │   │       │       │
//                                        └───────┴───────┘   └───────┴───────┘
[GAME] = LAYOUT_LR(
      _______ , _______ , _______ , _______ , _______ , _______ ,     _______ , _______ , _______ , _______ , _______ , TG(GAME),
      KC_Y  , KC_T  , KC_Q  , KC_W  , KC_E  , KC_R  ,     _______ , _______ , _______ , _______ , _______ , _______,
      KC_BSPC , ST_GUN , KC_A  , KC_S  , KC_D  , KC_F  ,     _______ , _______ , _______ , _______ , _______ , _______,
      KC_NO , KC_X  , KC_Z  , KC_V  , KC_C  , KC_G  ,     _______ , _______ , _______ , _______ , _______ , _______,
                      KC_LBRC , KC_RBRC ,                                     _______ , _______                ,
                                      KC_SPC , AT(KC_TAB) ,     _______ , _______                                ,
                                      _______ , KC_M  ,     _______ , _______                                ,
                                      _______ , _______ ,     _______ , _______
)
};

#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [GALLIUM] = { { LGUI(KC_LEFT), LGUI(KC_RGHT) }, { KC_VOLU, KC_VOLD } },
    [SYM]     = { { RM_VALU, RM_VALD },             { _______, _______ } },
    [NAV]     = { { _______, _______ },             { KC_BRIU, KC_BRID } },
    [WIN]     = { { _______, _______ },             { _______, _______ } },
    [MOUSE]   = { { _______, _______ },             { _______, _______ } },
    [GAME]    = { { _______, _______ },             { _______, _______ } },
};
#endif
// clang-format on

#ifdef POINTING_DEVICE_ENABLE
void pointing_device_init_user(void) {
  pointing_device_set_cpi(800);
  // always required before the auto mouse feature will work
  set_auto_mouse_enable(true);
}

static bool scrolling = false;

bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
  if (keycode == NAV_SPC) {
    scrolling = record->event.pressed;
  }
  return true;
}

report_mouse_t pointing_device_task_user(report_mouse_t mouse_report) {
  if (scrolling) {
    mouse_report.h = mouse_report.x;
    mouse_report.v = -mouse_report.y;
    mouse_report.x = 0;
    mouse_report.y = 0;
  }
  return mouse_report;
}
#endif

static bool ctrl_tab = false;
static bool alt_tab = false;
static bool gun_is_primary = true;
// A language switch happened after typing; add a space before next text key.
static bool ime_need_space = false;
static uint16_t ime_text_count = 0;

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
  case CT_COPY:
    if (record->tap.count) {
      if (record->event.pressed) {
        // Use Ctrl+Insert to copy across terminal and GUI apps.
        register_code16(C(KC_INS));
      } else {
        unregister_code16(C(KC_INS));
      }
      return false;
    }
    break;

  case AT_PSTE:
    if (record->tap.count) {
      if (record->event.pressed) {
        // Use Shift+Insert to paste across terminal and GUI apps.
        register_code16(S(KC_INS));
      } else {
        unregister_code16(S(KC_INS));
      }
      return false;
    }
    break;

  case GT_CUT:
    if (record->tap.count) {
      if (record->event.pressed) {
        register_code16(S(KC_DEL));
      } else {
        unregister_code16(S(KC_DEL));
      }
      return false;
    }
    break;

  case ST_GUN:
    if (record->tap.count) {
      if (record->event.pressed) {
        tap_code(gun_is_primary ? KC_2 : KC_1);
        gun_is_primary = !gun_is_primary;
      }
      return false;
    }
    break;

  case HOST:
    if (record->event.pressed) {
      SEND_STRING("127.0.0.1");
    }
    return false;

  case GATEWAY:
    if (record->event.pressed) {
      SEND_STRING("192.168.1.1");
    }
    return false;

  case DNS:
    if (record->event.pressed) {
      SEND_STRING("8.8.8.8");
    }
    return false;

  case ZEROS:
    if (record->event.pressed) {
      SEND_STRING("0.0.0.0");
    }
    return false;

  case NETMASK:
    if (record->event.pressed) {
      SEND_STRING("255.255.255.0");
    }
    return false;

  case FENCE:
    if (record->event.pressed) {
      ime_text_count = 0;
      ime_need_space = false;
      SEND_STRING_DELAY("```" SS_LSFT("\n\n") "```" SS_TAP(X_UP), 5);
    }
    return false;

  case OVER:
    if (record->event.pressed) {
      register_code16(LGUI(KC_O));
    } else {
      unregister_code16(LGUI(KC_O));
    }
    return false;

  case NLB:
    if (record->event.pressed) {
      ime_text_count = 0;
      ime_need_space = false;
      tap_code(KC_END);
      wait_ms(20);
      tap_code16(S(KC_ENT));
    }
    return false;

  case NLA:
    if (record->event.pressed) {
      ime_text_count = 0;
      ime_need_space = false;
      tap_code(KC_HOME);
      wait_ms(20);
      tap_code16(S(KC_ENT));
      wait_ms(20);
      tap_code(KC_UP);
    }
    return false;

  case IME:
    if (record->event.pressed) {
      caps_word_off();
      clear_oneshot_mods();
      tap_code16(LGUI(KC_SPACE));
      if (ime_text_count > 0) {
        ime_need_space = !ime_need_space;
      }
    }
    return false;

  case CTL_TAB:
    if (record->event.pressed) {
      if (!ctrl_tab) {
        ctrl_tab = true;
        register_code(KC_LCTL);
      }
      register_code(KC_TAB);
    } else {
      unregister_code(KC_TAB);
    }
    return false;

  case ALT_TAB:
    if (record->event.pressed) {
      if (!alt_tab) {
        alt_tab = true;
        // Right Alt: some apps open their menu on a lone left Alt tap.
        register_code(KC_RALT);
      }
      register_code(KC_TAB);
    } else {
      unregister_code(KC_TAB);
    }
    return false;

  case BS_WIN:
    if (record->event.pressed) {
      if (record->tap.count) {
        if (get_mods() & (MOD_MASK_CTRL | MOD_MASK_ALT | MOD_MASK_GUI)) {
          // A modified backspace deletes whole words; forget the text context.
          ime_text_count = 0;
          ime_need_space = false;
        } else if (ime_text_count > 0) {
          ime_text_count--;
        }
      }
    } else if (!record->tap.count) {
      if (ctrl_tab) {
        ctrl_tab = false;
        unregister_code(KC_LCTL);
      }
      if (alt_tab) {
        alt_tab = false;
        unregister_code(KC_RALT);
      }
    }
    break;

  default:
    if (record->event.pressed) {
      if (keycode != OS_LSFT) {
        if (ctrl_tab) {
          ctrl_tab = false;
          unregister_code(KC_LCTL);
        }
        if (alt_tab) {
          alt_tab = false;
          unregister_code(KC_RALT);
        }
      }

      if ((IS_QK_MOD_TAP(keycode) || IS_QK_LAYER_TAP(keycode)) &&
          !record->tap.count) {
        return true;
      }

      if (get_mods() & (MOD_MASK_CTRL | MOD_MASK_ALT | MOD_MASK_GUI)) {
        // A modified key is a shortcut, not text.
        ime_text_count = 0;
        ime_need_space = false;
        return true;
      }

      uint16_t tap_keycode = get_tap_keycode(keycode);
      // Sentence punctuation and closing brackets are attached to the text
      // before them; everything else gets a leading space.
      bool needs_leading_space = true;
      switch (tap_keycode) {
      case KC_EXLM:
      case KC_COMM:
      case KC_DOT:
      case KC_SCLN:
      case KC_COLN:
      case KC_QUES:
      case KC_RPRN:
      case KC_RBRC:
      case KC_RCBR:
        needs_leading_space = false;
        break;
      }

      // Shifted symbols (e.g. KC_EXLM = S(KC_1)) are text too.
      if (IS_QK_MODS(tap_keycode) &&
          QK_MODS_GET_MODS(tap_keycode) == MOD_BIT(KC_LSFT)) {
        tap_keycode = QK_MODS_GET_BASIC_KEYCODE(tap_keycode);
      }

      switch (tap_keycode) {
      case KC_A ... KC_Z:
      case KC_1 ... KC_0:
      case KC_MINS ... KC_SLSH:
        if (ime_need_space && ime_text_count > 0 && needs_leading_space) {
          tap_code(KC_SPC);
        }
        ime_need_space = false;
        if (ime_text_count < UINT16_MAX) {
          ime_text_count++;
        }
        break;

      case KC_BSPC:
      case KC_DEL:
        if (ime_text_count > 0) {
          ime_text_count--;
        }
        break;

      case KC_SPC:
        // A space typed by hand already separates the text, so drop any
        // pending space from an IME switch.
        ime_need_space = false;
        break;

      case CW_TOGG:
      case KC_LEFT_CTRL ... KC_RIGHT_GUI:
      case QK_ONE_SHOT_MOD ... QK_ONE_SHOT_MOD_MAX:
        break;

      default:
        ime_text_count = 0;
        ime_need_space = false;
        break;
      }
    }
    break;
  }

  return true;
}

bool caps_word_press_user(uint16_t keycode) {
  switch (keycode) {
  // Keycodes that continue Caps Word, with shift applied.
  case KC_A ... KC_Z:
    add_weak_mods(MOD_BIT(KC_LSFT)); // Apply shift to next key.
    return true;

  // Keycodes that continue Caps Word, without shifting.
  case KC_1 ... KC_0:
  case KC_BSPC:
  case KC_DEL:
  case KC_UNDS:
  case KC_MINS:
    return true;

  default:
    return false; // Deactivate Caps Word.
  }
}

bool get_speculative_hold(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) { // Enable speculative holding for these keys.
  case GT(KC_R):
  case AT(KC_T):
  case CT(KC_S):
  case AT(KC_TAB):
  case ST_GUN:
    return true;
  }
  return false; // Disable otherwise.
}

// Set by get_chordal_hold(), which runs before get_hold_on_other_key_press().
static uint16_t other_key;

bool get_chordal_hold(uint16_t keycode, keyrecord_t *record, uint16_t other_keycode, keyrecord_t *other_record) {
  other_key = other_keycode;
  return get_chordal_hold_default(record, other_record);
}

bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
  case SYM_ENT: // Avoids leaking shift in fast rolls, e.g. "~/" typed as "~?".
    return true;
  case BS_WIN: // Allows rolling OVER, ALT_TAB and CTL_TAB.
    return other_key == GT(KC_R) || other_key == AT(KC_T) || other_key == CT(KC_S);
  }
  return false;
}

socd_cleaner_t socd_opposing_pairs[] = {
    {{KC_W, KC_S}, SOCD_CLEANER_LAST},
    {{KC_A, KC_D}, SOCD_CLEANER_LAST},
};

layer_state_t layer_state_set_user(layer_state_t state) {
  // Drop NAV when SYM turns on, or NAV_SPC -> SYM_ENT rolls send NAV keys.
  if (IS_LAYER_ON_STATE(state, SYM) && !IS_LAYER_ON(SYM)) {
    state &= ~(1UL << NAV);
  }
  socd_cleaner_enabled = IS_LAYER_ON_STATE(state, GAME);
  return state;
}

/*
qmk:json:start
{
    "name": "LAYOUT_LR",
    "layout": [
        "_ x^x x^x x^x x^x x^x x^x _ x^x x^x x^x x^x x^x x^x",
        "_ x^x x^x x^x x^x x^x x^x _ x^x x^x x^x x^x x^x x^x",
        "_ x^x x^x x^x x^x x^x x^x _ x^x x^x x^x x^x x^x x^x",
        "_ x^x x^x x^x x^x x^x x^x _ x^x x^x x^x x^x x^x x^x",
        "_ _ _ _ _ x^x x^x _ _ _ _ _ _ _ _ _ x^x x^x _ _ _ _",
        "_ _ _ _ _ _ _ _ _ x^x x^x _ x^x x^x _ _ _ _ _ _ _ _",
        "_ _ _ _ _ _ _ _ _ x^x x^x _ x^x x^x _ _ _ _ _ _ _ _",
        "_ _ _ _ _ _ _ _ _ x^x x^x _ x^x x^x _ _ _ _ _ _ _ _"
    ],
    "comment_preview": {
        "keymap_overrides": {
            "KC_NO": "",
            "TG(GAME)": "GAME"
        }
    }
}
qmk:json:end
*/
