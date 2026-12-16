#pragma once

#include <stdbool.h>
#include <stddef.h>

/* Hub UI localization (gettext-style: the English source string is the key,
 * and anything without a translation falls back to English). */

typedef enum {
    TR_LANG_EN = 0,
    TR_LANG_ZH_HANT,
    TR_LANG_ZH_HANS,
} tr_panel_lang_t;

/* Map a locale/language tag (e.g. "zh_TW.UTF-8", "zh-Hant", "zh_CN") to a
 * supported language. Returns false when the tag is empty, "C"/"POSIX", or
 * not a language the Hub UI ships. */
bool tr_panel_lang_from_tag(const char *tag, tr_panel_lang_t *out);

/* Pick the UI language from TAILREMOTE_LANG, then LANGUAGE, LC_ALL,
 * LC_MESSAGES and LANG. When can_render_cjk is false (Pango missing, so only
 * the Cairo toy font path is available) the UI stays in English. */
void tr_panel_i18n_init(bool can_render_cjk);

void tr_panel_i18n_set(tr_panel_lang_t lang);
tr_panel_lang_t tr_panel_i18n_current(void);

/* Translate an English UI string. Keeps printf format checking working when
 * the result is used as a format string. */
const char *tr_panel_tr(const char *en) __attribute__((format_arg(1)));

/* Drop a trailing partial UTF-8 sequence left by snprintf truncation. */
void tr_panel_utf8_trim(char *s);

#define TR_(s) tr_panel_tr(s)
