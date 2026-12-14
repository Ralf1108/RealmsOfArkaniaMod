/*
 * skript_bild.c - Befehle teilebild und teilebild_ende: ein Bild aus einzeln sichtbaren Teilen, zum Beispiel eine Schatzkarte
 *
 * Nach show_treasure_map() (frueher seg025), ohne feste Datei und Nummern.
 */
#include <stdio.h>

#include "v302de.h"
#include "common.h"
#include "skript.h"
#include "seg002.h"
#include "seg004.h"
#include "seg008.h"
#include "seg025.h"
#include "seg026.h"
#include "seg027.h"
#include "seg028.h"
#include "seg029.h"

static int32_t reise_bak;

static void schirm(int x1, int y1, int x2, int y2, uint8_t *quelle)
{
	g_pic_copy.x1 = x1; g_pic_copy.y1 = y1; g_pic_copy.x2 = x2; g_pic_copy.y2 = y2;
	g_pic_copy.src = quelle; g_pic_copy.dst = g_vga_memstart;
	do_pic_copy(0);
}

/* datei, sichtbar, x, y, anzahl. Die drei Listen sind Merker oder Variablen */
int32_t bf_teilebild(int n, const int32_t *w)
{
	struct nvf_extract_desc nvf; signed int breite, hoehe, i; int32_t laenge; int h;

	g_special_screen = 1;
	reise_bak = g_pp20_index;
	g_pp20_index = -1;
	disable_ani();

	h = load_archive_file(w[0]);
	read_archive_file(h, (uint8_t *)g_buffer9_ptr, 30000);
	laenge = get_archive_file_length(h);
	close(h);

	wait_for_vsync();
	set_palette(g_palette_allblack2, 0, 0x20);
	do_fill_rect(g_vga_memstart, 0, 0, 319, 199, 0);
	call_mouse_bg();

	for (i = 0; i < w[4]; i++) {
		if (!skript_merker_wert(w[1], i)) continue;
		nvf.dst = (uint8_t *)g_buffer9_ptr + 30000L;
		nvf.src = (uint8_t *)g_buffer9_ptr;
		nvf.image_num = i;
		nvf.compression_type = 0;
		nvf.width = &breite;
		nvf.height = &hoehe;
		process_nvf_extraction(&nvf);
		{
			const int x = skript_merker_wert(w[2], i), y = skript_merker_wert(w[3], i);
			schirm(x, y, x + breite - 1, y + hoehe - 1, (uint8_t *)g_buffer9_ptr + 30000L);
		}
	}
	wait_for_vsync();
	set_palette((uint8_t *)g_buffer9_ptr + laenge - 0x60L, 0, 0x20);
	call_mouse();
	return 0;
}

int32_t bf_teilebild_ende(int n, const int32_t *w)
{
	vsync_or_key(1000);

	if (g_renderbuf_in_use_flag) {
		call_mouse_bg();
		wait_for_vsync();
		set_palette(g_renderbuf_ptr + 64000 + 2, 0, 0x20);
		schirm(0, 0, 319, 199, g_renderbuf_ptr);
		call_mouse();
		g_renderbuf_in_use_flag = 0;
		g_special_screen = 0;
		g_pp20_index = reise_bak;
	} else {
		g_current_ani = -1;
		g_request_refresh = 1;
		g_area_prepared = AREA_TYPE_NONE;
		g_special_screen = 0;
		draw_main_screen();
	}
	return 0;
}
