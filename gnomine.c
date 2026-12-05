/* stand-alone gnome-2-era gnomine
        gcc -o gnomine gnomine.c `pkg-config --libs --cflags gtk+-2.0 `
*/
/*
 * Copyright (C) 1995-1997, 2003 Peter Mattis, Spencer Kimball and Josh MacDonald
 *               2001, 2003 Iain Holmes
 *               2001 Mark McLoughlin
 *               2004 Richard Hoelscher
 *               2003 William Jon McCann
 *               2012 Linda
 */

/* games-preimage.h

   This library is free software; you can redistribute it and'or modify
   it under the terms of the GNU Library General Public License as published 
   by the Free Software Foundation; either version 2, or (at your option)
   any later version.

   This library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU Library General Public License for more details.

   You should have received a copy of the GNU Library General Public License
   along with this library; if not, write to the Free Software
   Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
*/

/*
 * Mines for GNOME
 * Author:                Pista <szekeres@cyberspace.mht.bme.hu>
 *
 * This game is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2, or (at your option)
 * any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.    See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA    02111-1307
 * USA
 */

#include <gtk/gtk.h>
#include <gtk/gtklabel.h>
#include <gtk/gtkframe.h>
#include <gtk/gtkwidget.h>
#include <gdk/gdk.h>
#include <gdk/gdkkeysyms.h>
#include <glib/gmacros.h>
#include <time.h>
#include <glib.h>
#include <string.h>
#include <stdlib.h>

G_BEGIN_DECLS
#define GAMES_TYPE_CLOCK            (games_clock_get_type ())
#define GAMES_CLOCK(obj)            (G_TYPE_CHECK_INSTANCE_CAST ((obj), GAMES_TYPE_CLOCK, GamesClock))
#define GAMES_CLOCK_CLASS(klass)    (G_TYPE_CHECK_CLASS_CAST ((klass), GAMES_TYPE_CLOCK, GamesClockClass))
#define GAMES_IS_CLOCK(obj)         (G_TYPE_CHECK_INSTANCE_TYPE ((obj), GAMES_TYPE_CLOCK))
#define GAMES_IS_CLOCK_CLASS(klass) (G_TYPE_CHECK_CLASS_TYPE ((klass), GAMES_TYPE_CLOCK))
 typedef struct _GamesClock {
    GtkLabel label;

    guint timer_id;

    time_t seconds;
    time_t stopped;
} GamesClock;

typedef struct _GamesClockClass {
    GtkLabelClass parent_class;
} GamesClockClass;

GType games_clock_get_type(void);
GtkWidget *games_clock_new(void);
void games_clock_start(GamesClock * clock);
void games_clock_stop(GamesClock * clock);
void games_clock_set_seconds(GamesClock * clock, time_t seconds);
time_t games_clock_get_seconds(GamesClock * clock);
void games_clock_add_seconds(GamesClock * clock, time_t seconds);

G_END_DECLS
#define GAMES_TYPE_FRAME            (games_frame_get_type ())
#define GAMES_FRAME(obj)            (G_TYPE_CHECK_INSTANCE_CAST ((obj), GAMES_TYPE_FRAME, GamesFrame))
#define GAMES_FRAME_CLASS(klass)    (G_TYPE_CHECK_CLASS_CAST ((klass), GAMES_TYPE_FRAME, GamesFrameClass))
#define IS_GAMES_FRAME(obj)         (G_TYPE_CHECK_INSTANCE_TYPE ((obj), GAMES_TYPE_FRAME))
#define IS_GAMES_FRAME_CLASS(klass) (G_TYPE_CHECK_CLASS_TYPE ((klass), GAMES_TYPE_FRAME))
#define GAMES_FRAME_GET_CLASS(obj)  (G_TYPE_INSTANCE_GET_CLASS ((obj), GAMES_TYPE_FRAME, GamesFrameClass))
typedef struct _GamesFrame GamesFrame;
typedef struct _GamesFrameClass GamesFrameClass;

struct _GamesFrame {
    GtkFrame parent_instance;
};

struct _GamesFrameClass {
    GtkFrameClass parent_class;

    /* Padding for future expansion */
    void (*_games_reserved1) (void);
    void (*_games_reserved2) (void);
    void (*_games_reserved3) (void);
    void (*_games_reserved4) (void);
};

GType
games_frame_get_type(void)
 G_GNUC_CONST;
GtkWidget *
games_frame_new(const gchar * label);
void
games_frame_set_label(GamesFrame * frame, const gchar * label);

#ifndef GAMES_PREIMAGE_H
#define GAMES_PREIMAGE_H

G_BEGIN_DECLS
#define GAMES_TYPE_PREIMAGE             (games_preimage_get_type ())
#define GAMES_PREIMAGE(obj)             (G_TYPE_CHECK_INSTANCE_CAST((obj), GAMES_TYPE_PREIMAGE, GamesPreimage))
#define GAMES_PREIMAGE_CLASS(klass)     (G_TYPE_CHECK_CLASS_CAST ((klass), GAMES_TYPE_PREIMAGE, GamesPreimageClass))
#define GAMES_IS_PREIMAGE(obj)          (G_TYPE_CHECK_INSTANCE_TYPE ((obj), GAMES_TYPE_PREIMAGE))
#define GAMES_IS_PREIMAGE_CLASS(klass)  (G_TYPE_CHECK_CLASS_TYPE ((klass), GAMES_TYPE_PREIMAGE))
#define GAMES_GET_PREIMAGE_CLASS(obj)   (G_TYPE_INSTANCE_GET_CLASS ((obj), GAMES_TYPE_PREIMAGE, GamesPreimageClass))
typedef struct _GamesPreimage {
    GObject parent;

    gboolean scalable;
    gint width;
    gint height;
    /* scalable source data */
    guchar *srcbuffer;
    gsize srcsize;
    /* raster pixbuf data */
    GdkPixbuf *pixbuf;
} GamesPreimage;

typedef struct _GamesPreimageClass {
    GObjectClass parent;
} GamesPreimageClass;

GType
games_preimage_get_type(void);

GdkPixbuf *
games_preimage_render(GamesPreimage * preimage, gint width, gint height, GError ** error);

gboolean
games_preimage_is_scalable(GamesPreimage * preimage);

G_END_DECLS
#endif                /* GAMES_PREIMAGE_H */
#ifndef __GTK_MINEFIELD_H__
#define __GTK_MINEFIELD_H__
enum {
    MINE_NOMARK = 0,
    MINE_MARKED,
    MINE_QUESTION
};

/* Return valuse from the hint function. */
enum {
    MINEFIELD_HINT_ACCEPTED,    /* We successfully revealed a single square. */
    MINEFIELD_HINT_NO_GAME,    /* The game hasn't started. */
    MINEFIELD_HINT_ALL_MINES    /* All the remaining squares are mines. */
};

#define GTK_TYPE_MINEFIELD            (gtk_minefield_get_type ())
#define GTK_MINEFIELD(obj)            (G_TYPE_CHECK_INSTANCE_CAST ((obj), GTK_TYPE_MINEFIELD, GtkMineField))
#define GTK_MINEFIELD_CLASS(klass)    (G_TYPE_CHECK_CLASS_CAST ((klass), GTK_TYPE_MINEFIELD, GtkMineFieldClass))
#define GTK_IS_MINEFIELD(obj)         (G_TYPE_CHECK_INSTANCE_TYPE ((obj), GTK_TYPE_MINEFIELD))
#define GTK_IS_MINEFIELD_CLASS(klass) (G_TYPE_CHECK_CLASS_TYPE ((klass), GTK_TYPE_MINEFIELD))
#define GTK_MINEFIELD_GET_CLASS(obj)  (G_TYPE_INSTANCE_GET_CLASS ((obj), GTK_TYPE_MINEFIELD, GtkMineFieldClass))

typedef struct _GtkMineField GtkMineField;
typedef struct _GtkMineFieldClass GtkMineFieldClass;

struct _Mine {
    guint mined:1;
    guint shown:1;
    guint marked:2;
    guint down:1;
    guint neighbours;
};

typedef struct _Mine mine;

typedef struct _Sign sign;

struct _Sign {
    GamesPreimage *preimage;
    GdkPixbuf *scaledpixbuf;

    gint width;
    gint height;
};

struct _GtkMineField {
    GtkWidget widget;
    guint xsize, ysize;
    guint mcount;
    mine *mines;
    guint flag_count;
    guint shown;
    gint cdown;
    guint cdownx;
    guint cdowny;
    gint bdown[3];
    gint lose;
    gint win;
    gint multi_mode;
    gint action;
    sign flag;
    sign mine;
    sign question;
    sign bang;
    GRand *grand;
    GdkGC *thick_line;

    gboolean started;

    struct {
        PangoLayout *layout;
        gint dx, dy;
    } numstr[12];
    guint minesize;
    gint in_play;

    gboolean use_question_marks;
};

struct _GtkMineFieldClass {
    GtkWidgetClass parent_class;
    void (*marks_changed) (GtkMineField * mfield);
    void (*explode) (GtkMineField * mfield);
    void (*look) (GtkMineField * mfield);
    void (*unlook) (GtkMineField * mfield);
    void (*win) (GtkMineField * mfield);
    void (*hint_used) (GtkMineField * mfield);
};

#define MINESIZE_MIN 12

GType
gtk_minefield_get_type(void);
GtkWidget *
gtk_minefield_new(void);

void
gtk_minefield_set_size(GtkMineField * mfield, guint xsize, guint ysize);
void
gtk_minefield_restart(GtkMineField * mfield);
void
gtk_minefield_set_use_question_marks(GtkMineField * mfield, gboolean use_question_marks);
gint
gtk_minefield_hint(GtkMineField * mfield);

#endif

/*
 * Auxillary data so we can use a single index to reference surrounding
 * cells.
 */
static const struct {
    gint x;
    gint y;
} neighbour_map[8] = {
    {
    -1, 1}, {
    0, 1}, {
    1, 1}, {
    1, 0}, {
    1, -1}, {
    0, -1}, {
    -1, -1}, {
    -1, 0}
};

#define N_FOR_FLAG 9
#define N_FOR_BANG 10
#define N_FOR_MINE 11

/*
 * The colours for the numbers. The empty first entry allows us to use the
 * number as a direct index.
 */
static guint16 num_colors[12][3] = {
    {0x0000, 0x0000, 0x0000},    /* 0Black, not used */
    {0x0000, 0x0000, 0xffff},    /* 1Blue    */
    {0x0000, 0xa0a0, 0x0000},    /* 2Green */
    {0xffff, 0x0000, 0x0000},    /* 3Red     */
    {0x0000, 0x0000, 0x7fff},    /* 4Dark Blue */
    {0xa0a0, 0x0000, 0x0000},    /* 5Dark Red     */
    {0x0000, 0xffff, 0xffff},    /* 6Cyan */
    {0xa0a0, 0x0000, 0xa0a0},    /* 7Dark Violet */
    {0x0000, 0x0000, 0x0000},    /*8 Black */
    {0xbbbb, 0x2a2a, 0x2a2a},    /* 9flag */
    {0xffff, 0x0000, 0x0000},    /*10 */
    {0x0000, 0x0000, 0x0000},    /*11 */
};

/* The signal list for the widget. */
enum {
    MARKS_CHANGED_SIGNAL = 0,
    EXPLODE_SIGNAL,
    LOOK_SIGNAL,
    UNLOOK_SIGNAL,
    WIN_SIGNAL,
    HINT_SIGNAL,
    LAST_SIGNAL
};

/*
 * The list of actions that can be performed when a mose button is pressed.
 */
enum {
    NO_ACTION,
    SHOW_ACTION,
    MAYBE_SHOW_ACTION,
    CLEAR_ACTION,
    FLAG_ACTION
};

/* Static data for the minefield class. */
static gint minefield_signals[LAST_SIGNAL];
static GtkWidgetClass *minefield_parent_class;

/* Prototypes */
static inline gint cell_idx_no_checks(GtkMineField * mfield, guint x, guint y);
static gint cell_idx(GtkMineField * mfield, guint x, guint y);
static void gtk_mine_draw(GtkMineField * mfield, guint x, guint y);
static gint gtk_minefield_button_press(GtkWidget * widget, GdkEventButton * event);
static gint gtk_minefield_button_release(GtkWidget * widget, GdkEventButton * event);
static void gtk_minefield_check_field(GtkMineField * mfield, gint x, gint y);
static void gtk_minefield_class_init(GtkMineFieldClass * class);
static gint gtk_minefield_expose(GtkWidget * widget, GdkEventExpose * event);
static void gtk_minefield_init(GtkMineField * mfield);
static void gtk_minefield_lose(GtkMineField * mfield);
static gint gtk_minefield_motion_notify(GtkWidget * widget, GdkEventMotion * event);
static void gtk_minefield_multi_release(GtkMineField * mfield, guint x, guint y, guint c, guint really);
static void gtk_minefield_randomize(GtkMineField * mfield, int curloc);
static void gtk_minefield_realize(GtkWidget * widget);
static void gtk_minefield_show(GtkMineField * mfield, guint x, guint y);
static void gtk_minefield_size_allocate(GtkWidget * widget, GtkAllocation * allocation);
static void gtk_minefield_size_request(GtkWidget * widget, GtkRequisition * requisition);
static void gtk_minefield_toggle_mark(GtkMineField * mfield, guint x, guint y);
static void gtk_minefield_unrealize(GtkWidget * widget);
static void gtk_minefield_win(GtkMineField * mfield);
static int gtk_minefield_check_cell(GtkMineField * mfield, guint x, guint y);
static void gtk_minefield_multi_press(GtkMineField * mfield, guint x, guint y, gint c);
/* end prototypes */

/*
 * The abstraction of the coordinate system. Note that this is inline code
 * that does no checking, use it sparsely. If in doubt, use cell_idx instead.
 */
static inline gint
cell_idx_no_checks(GtkMineField * mfield, guint x, guint y) {
    return x + y * mfield->xsize;
}

/*
 * Converts 2D minefield coordinates into a 1D array index. Note that this is
 * used extensively for checking the validity of coordinates. If the
 * coordinates are not valid then it returns -1.
 */
static gint
cell_idx(GtkMineField * mfield, guint x, guint y) {
    if ( /*x >= 0 && */ x < mfield->xsize &&
        /*  y >= 0 && */ y < mfield->ysize)
        return cell_idx_no_checks(mfield, x, y);

    return -1;
}

static void
gtk_minefield_setup_numbers(GtkMineField * mfield) {
    int minesize, pixel_sz, i;
    static gint last_size = 0;

    minesize = mfield->minesize;

    pixel_sz = minesize - 2;
    if (pixel_sz > 999)
        pixel_sz = 999;

    if (last_size == pixel_sz)
        return;
    last_size = pixel_sz;

    for (i = 0; i < 12; i++) {
        gchar text[2];
        PangoLayout *layout;
        PangoAttrList *alist;
        PangoAttribute *attr;
        PangoFontDescription *font_desc;
        PangoRectangle extent;
        guint64 font_size;

        /* free an existing layout ... */
        if (mfield->numstr[i].layout)
            g_object_unref(mfield->numstr[i].layout);

        if (i < 9)
            text[0] = '0' + i;
        else if (i == N_FOR_FLAG)
            text[0] = 'F';
        else if (i == N_FOR_BANG)
            text[0] = 'M';
        else if (i == N_FOR_MINE)
            text[0] = 'm';
        text[1] = '\0';
        layout = gtk_widget_create_pango_layout(GTK_WIDGET(mfield), text);

        /* set attributes for the layout */
        alist = pango_attr_list_new();

        /* colour */
        attr = pango_attr_foreground_new(num_colors[i][0], num_colors[i][1], num_colors[i][2]);
        attr->start_index = 0;
        attr->end_index = G_MAXUINT;
        pango_attr_list_insert(alist, attr);

        /* do the font */
        font_desc = pango_font_description_new();
        pango_font_description_set_family(font_desc, "sans-serif");
        font_size = pixel_sz * PANGO_SCALE * .85;
        pango_font_description_set_absolute_size(font_desc, font_size);
        pango_font_description_set_weight(font_desc, PANGO_WEIGHT_BOLD);
        attr = pango_attr_font_desc_new(font_desc);

        attr->start_index = 0;
        attr->end_index = G_MAXUINT;
        pango_attr_list_insert(alist, attr);

        pango_layout_set_attributes(layout, alist);
        pango_layout_set_alignment(layout, PANGO_ALIGN_CENTER);

        pango_font_description_free(font_desc);
        pango_attr_list_unref(alist);

        mfield->numstr[i].layout = layout;

        pango_layout_get_extents(layout, NULL, &extent);

        /*
         * The +1 is necessary since these coordinates are with
         * respect to minesize, not pixel_sz (the difference is 2).
         */
        mfield->numstr[i].dx = (pixel_sz - extent.width / PANGO_SCALE) / 2 + 1;
        mfield->numstr[i].dy = (pixel_sz - extent.height / PANGO_SCALE) / 2 + 1;
    }
}

static void
gtk_minefield_realize(GtkWidget * widget) {
    GtkMineField *mfield;
    GdkWindowAttr attributes;
    gint attributes_mask;

    g_return_if_fail(widget != NULL);
    g_return_if_fail(GTK_IS_MINEFIELD(widget));

    mfield = GTK_MINEFIELD(widget);
    GTK_WIDGET_SET_FLAGS(widget, GTK_REALIZED);

    attributes.window_type = GDK_WINDOW_CHILD;
    attributes.x = widget->allocation.x;
    attributes.y = widget->allocation.y;
    attributes.width = widget->allocation.width;
    attributes.height = widget->allocation.height;
    attributes.wclass = GDK_INPUT_OUTPUT;
    attributes.visual = gtk_widget_get_visual(widget);
    attributes.colormap = gtk_widget_get_colormap(widget);
    attributes.event_mask = gtk_widget_get_events(widget);
    attributes.event_mask |= GDK_EXPOSURE_MASK |
     GDK_BUTTON_PRESS_MASK | GDK_BUTTON_RELEASE_MASK | GDK_POINTER_MOTION_MASK;

    attributes_mask = GDK_WA_X | GDK_WA_Y | GDK_WA_VISUAL | GDK_WA_COLORMAP;

    widget->window = gdk_window_new(widget->parent->window, &attributes, attributes_mask);
    gdk_window_set_user_data(widget->window, mfield);

    widget->style = gtk_style_attach(widget->style, widget->window);
    gtk_style_set_background(widget->style, widget->window, GTK_STATE_ACTIVE);
}

static void
gtk_minefield_unrealize(GtkWidget * widget) {
    g_return_if_fail(widget != NULL);
    g_return_if_fail(GTK_IS_MINEFIELD(widget));

    if (GTK_WIDGET_CLASS(minefield_parent_class)->unrealize)
        (*GTK_WIDGET_CLASS(minefield_parent_class)->unrealize) (widget);
}

/* The frame makes sure that the minefield is allocated the correct size */
/*
 * This is the standard allocate routine - it could be removed and the
 * parents routine inherited
 */
static void
gtk_minefield_size_allocate(GtkWidget * widget, GtkAllocation * allocation) {
    guint minesize, width, height;
    guint xofs, yofs;
    GtkMineField *mfield;

    widget->allocation = *allocation;

    mfield = GTK_MINEFIELD(widget);

    if (GTK_WIDGET_REALIZED(widget)) {
        minesize = MIN(allocation->width / mfield->xsize, allocation->height / mfield->ysize);
        mfield->minesize = minesize;
        width = mfield->xsize * minesize;
        height = mfield->ysize * minesize;
        xofs = allocation->x + (allocation->width - width) / 2;
        yofs = allocation->y + (allocation->height - height) / 2;

        if (!mfield->thick_line)
            mfield->thick_line = gdk_gc_new(widget->window);
        gdk_gc_copy(mfield->thick_line, widget->style->black_gc);
        gdk_gc_set_line_attributes(mfield->thick_line,
                       MAX(1, 0.1 * minesize), GDK_LINE_SOLID, GDK_CAP_ROUND, GDK_JOIN_ROUND);

        gdk_window_move_resize(widget->window, xofs, yofs, width, height);
    }
}

static void
gtk_minefield_size_request(GtkWidget * widget, GtkRequisition * requisition) {
    GtkMineField *mf = GTK_MINEFIELD(widget);
    /*
     * request the minimum size - to allow the widget window to be
     * resized
     */
    requisition->width = mf->xsize * MINESIZE_MIN;
    requisition->height = mf->ysize * MINESIZE_MIN;
}

static void
gtk_mine_draw(GtkMineField * mfield, guint x, guint y) {
    int c = cell_idx(mfield, x, y);
    int noshadow;
    gboolean clicked;
    int n;
    guint minesize;
    static GdkGC *dots;
    static const char stipple_data[] = { 0x03, 0x03, 0x0c, 0x0c };
    static GdkPixmap *stipple = NULL;
    GtkWidget *widget = GTK_WIDGET(mfield);
    GdkRectangle rect;

    g_return_if_fail(c != -1);

    /*
     * This gives us a dotted line to increase the contrast between
     * buttons and the "sea".
     */
    if (stipple == NULL) {
        stipple = gdk_bitmap_create_from_data(NULL, stipple_data, 4, 4);
        dots = gdk_gc_new(widget->window);
        gdk_gc_copy(dots, widget->style->dark_gc[2]);
        gdk_gc_set_stipple(dots, stipple);
        g_object_unref(stipple);
        gdk_gc_set_fill(dots, GDK_STIPPLED);
    }
    minesize = mfield->minesize;

    noshadow = mfield->mines[c].shown;

    clicked = mfield->mines[c].down;

    /* gtk_paint_box needs a clipping rectangle. */
    rect.x = x * minesize;
    rect.y = y * minesize;
    rect.width = minesize;
    rect.height = minesize;

    if (noshadow) {        /* draw grid on ocean floor */
        gtk_paint_box(widget->style,
                  widget->window,
                  clicked ? GTK_STATE_ACTIVE : GTK_STATE_NORMAL,
                  GTK_SHADOW_IN, &rect, widget, "button", x * minesize, y * minesize, minesize, minesize);
        if (y == 0) {    /* top row only */
            gdk_draw_line(widget->window,    /* top */
                      dots, x * minesize, 0, x * minesize + minesize - 1, 0);
        }
        if (x == 0) {    /* left column only */
            gdk_draw_line(widget->window,    /* left */
                      dots, 0, y * minesize, 0, y * minesize + minesize - 1);
        }
        gdk_draw_line(widget->window,    /* right */
                  dots,
                  x * minesize + minesize - 1,
                  y * minesize, x * minesize + minesize - 1, y * minesize + minesize - 1);
        gdk_draw_line(widget->window,    /* bottom */
                  dots,
                  x * minesize,
                  y * minesize + minesize - 1, x * minesize + minesize - 1, y * minesize + minesize - 1);

    } else {        /* draw shadow around possible mine location */
        gtk_paint_box(widget->style,
                  widget->window,
                  clicked ? GTK_STATE_ACTIVE : GTK_STATE_SELECTED,
                  clicked ? GTK_SHADOW_IN : GTK_SHADOW_OUT,
                  &rect, widget, "button", x * minesize, y * minesize, minesize, minesize);
    }

    if (mfield->mines[c].shown && !mfield->mines[c].mined) {
        if ((n = mfield->mines[c].neighbours) != 0) {
            g_assert(n >= 0 && n <= 9);
            gdk_draw_layout(widget->window,
                    widget->style->black_gc,
                    x * minesize + mfield->numstr[n].dx,
                    y * minesize + mfield->numstr[n].dy, PANGO_LAYOUT(mfield->numstr[n].layout));
        }
    } else if (mfield->mines[c].marked == MINE_MARKED) {
        gdk_draw_layout(widget->window,
                widget->style->black_gc,
                x * minesize + mfield->numstr[N_FOR_FLAG].dx,
                y * minesize + mfield->numstr[N_FOR_FLAG].dy,
                PANGO_LAYOUT(mfield->numstr[N_FOR_FLAG].layout));

        if (mfield->lose && mfield->mines[c].mined != 1) {
            int x1 = x * minesize + 0.1 * minesize;
            int y1 = y * minesize + 0.1 * minesize;
            int x2 = x * minesize + 0.9 * minesize;
            int y2 = y * minesize + 0.9 * minesize;

            gdk_draw_line(widget->window, mfield->thick_line, x1, y1, x2, y2);
            gdk_draw_line(widget->window, mfield->thick_line, x1, y2, x2, y1);
        }
    } else if (mfield->lose && mfield->mines[c].mined && mfield->mines[c].shown) {

        gdk_draw_layout(widget->window,
                widget->style->black_gc,
                x * minesize + mfield->numstr[N_FOR_BANG].dx,
                y * minesize + mfield->numstr[N_FOR_BANG].dy,
                PANGO_LAYOUT(mfield->numstr[N_FOR_BANG].layout));

    }

    else if (mfield->lose && mfield->mines[c].mined) {

        gdk_draw_layout(widget->window,
                widget->style->black_gc,
                x * minesize + mfield->numstr[N_FOR_MINE].dx,
                y * minesize + mfield->numstr[N_FOR_MINE].dy,
                PANGO_LAYOUT(mfield->numstr[N_FOR_MINE].layout));
    }
}

static gint
gtk_minefield_expose(GtkWidget * widget, GdkEventExpose * event) {
    g_return_val_if_fail(widget != NULL, FALSE);
    g_return_val_if_fail(GTK_IS_MINEFIELD(widget), FALSE);
    g_return_val_if_fail(event != NULL, FALSE);

    if (GTK_WIDGET_DRAWABLE(widget)) {
        guint x1, y1, x2, y2, x, y;
        GtkMineField *mfield = GTK_MINEFIELD(widget);
        GdkRectangle *area = &event->area;

        /* mine square numbers must be resized to fit the mine size
           gtk_minefield_setup_signs(mfield); */
        gtk_minefield_setup_numbers(mfield);

        if (area) {
            x1 = area->x / mfield->minesize;
            y1 = area->y / mfield->minesize;
            x2 = (area->x + area->width - 1) / mfield->minesize;
            y2 = (area->y + area->height - 1) / mfield->minesize;
        } else {
            x1 = 0;
            y1 = 0;
            x2 = mfield->xsize - 1;
            y2 = mfield->ysize - 1;
        }

        /*
         * These are necessary because we get an expose call before a
         * resize at the old size, but after we have changed our
         * data.
         */
        if (x2 >= mfield->xsize)
            x2 = mfield->xsize - 1;
        if (y2 >= mfield->ysize)
            y2 = mfield->ysize - 1;

        for (x = x1; x <= x2; x++)
            for (y = y1; y <= y2; y++)
                gtk_mine_draw(mfield, x, y);
    }
    return FALSE;
}

static int
gtk_minefield_check_cell(GtkMineField * mfield, guint x, guint y) {
    guint changed;
    gint c;
    guint i;
    gint nx, ny;

    changed = 0;

    for (i = 0; i < 8; i++) {
        nx = x + neighbour_map[i].x;
        ny = y + neighbour_map[i].y;
        if ((c = cell_idx(mfield, nx, ny)) != -1) {
            if (mfield->mines[c].shown == 0 && mfield->mines[c].marked == MINE_NOMARK) {
                mfield->mines[c].shown = 1;
                mfield->shown++;
                gtk_mine_draw(mfield, nx, ny);
                changed = 1;
            }
        }
    }
    return changed;
}

static void
gtk_minefield_check_field(GtkMineField * mfield, gint x, gint y) {
    gint c;
    guint changed;

    gint x1, y1, x2, y2;
    gint cx1, cx2, cy1, cy2;

    cx1 = cx2 = x;
    cy1 = cy2 = y;

    do {
        x1 = cx1 - 1;
        y1 = cy1 - 1;
        x2 = cx2 + 1;
        y2 = cy2 + 1;

        if (x1 < 0)
            x1 = 0;
        if (y1 < 0)
            y1 = 0;
        if ((guint)x2 >= mfield->xsize)
            x2 = mfield->xsize - 1;
        if ((guint)y2 >= mfield->ysize)
            y2 = mfield->ysize - 1;

        changed = 0;
        for (x = x1; x <= x2; x++) {
            for (y = y1; y <= y2; y++) {
                c = cell_idx_no_checks(mfield, x, y);
                if (mfield->mines[c].neighbours == 0 && mfield->mines[c].shown == 1) {
                    changed |= gtk_minefield_check_cell(mfield, x, y);
                    if (changed) {
                        if (x < cx1)
                            cx1 = x;
                        if (x > cx2)
                            cx2 = x;
                        if (y < cy1)
                            cy1 = y;
                        if (y > cy2)
                            cy2 = y;
                    }
                }
            }
        }
    } while (changed);

    if (mfield->shown == mfield->xsize * mfield->ysize - mfield->mcount) {
        gtk_minefield_win(mfield);
    }
}

static void
gtk_minefield_lose(GtkMineField * mfield) {
    g_signal_emit(G_OBJECT(mfield), minefield_signals[EXPLODE_SIGNAL], 0, NULL);
    mfield->lose = 1;
    gtk_widget_queue_draw(GTK_WIDGET(mfield));
}

static void
gtk_minefield_win(GtkMineField * mfield) {
    guint x, y, c;

    /* mark any unmarked mines and update displayed total */
    for (x = 0; x < mfield->xsize; x++) {
        for (y = 0; y < mfield->ysize; y++) {
            c = x + y * mfield->xsize;
            if (mfield->mines[c].shown == 0 &&    /* not shown & not
                                 * marked */
                mfield->mines[c].marked != MINE_MARKED) {

                mfield->mines[c].marked = MINE_MARKED;    /* mark it */
                gtk_mine_draw(mfield, x, y);    /* draw it */
                mfield->flag_count++;    /* up the count */
                g_signal_emit(GTK_OBJECT(mfield),    /* display the count */
                          minefield_signals[MARKS_CHANGED_SIGNAL], 0, NULL);
            }
        }
    }

    mfield->win = 1;

    /* now stop the clock.    (MARKS_CHANGED_SIGNAL starts it) */
    /*
     * Make sure this is the last thing called so it is safe to start a
     * new game in the win_signal handler.
     */
    g_signal_emit(GTK_OBJECT(mfield), minefield_signals[WIN_SIGNAL], 0, NULL);
}

static void
gtk_minefield_randomize(GtkMineField * mfield, int curloc) {
    gint i, j;
    guint x, y;
    guint n;
    gint cidx;
    gboolean adj_found;

    /*
     * randomly set the mines, but avoid the current and adjacent
     * locations
     */

    x = curloc % mfield->xsize;
    y = curloc / mfield->xsize;

    for (n = 0; n < mfield->mcount;) {
        i = g_rand_int_range(mfield->grand, 0, mfield->xsize * mfield->ysize);

        if (!mfield->mines[i].mined && i != curloc) {
            adj_found = FALSE;

            for (j = 0; j < 8; j++)
                adj_found |= (i == cell_idx(mfield, x + neighbour_map[j].x, y + neighbour_map[j].y));

            if (!adj_found) {
                mfield->mines[i].mined = 1;
                n++;
            }
        }
    }

    /* load neighborhood numbers */
    for (x = 0; x < mfield->xsize; x++) {
        for (y = 0; y < mfield->ysize; y++) {
            n = 0;
            for (i = 0; i < 8; i++) {
                if (((cidx = cell_idx(mfield, x + neighbour_map[i].x,
                              y + neighbour_map[i].y)) != -1) && mfield->mines[cidx].mined) {
                    n++;
                }
            }
            mfield->mines[x + mfield->xsize * y].neighbours = n;
        }
    }
}

static void
gtk_minefield_show(GtkMineField * mfield, guint x, guint y) {
    int c = cell_idx(mfield, x, y);

    g_return_if_fail(c != -1);

    /* make sure first click isn't on a mine */
    if (!mfield->in_play) {
        mfield->in_play = 1;
        gtk_minefield_randomize(mfield, c);
    }
    if (mfield->mines[c].marked != MINE_MARKED && mfield->mines[c].shown != 1) {
        mfield->mines[c].shown = 1;
        mfield->shown++;
        gtk_mine_draw(mfield, x, y);
        if (mfield->mines[c].mined == 1) {
            gtk_minefield_lose(mfield);
        } else {
            gtk_minefield_check_field(mfield, x, y);
        }
    }
}

static void
gtk_minefield_toggle_mark(GtkMineField * mfield, guint x, guint y) {
    int c = cell_idx(mfield, x, y);

    g_return_if_fail(c != -1);

    if (mfield->mines[c].shown != 0) {    /* nothing to toggle */
        return;
    }
    switch (mfield->mines[c].marked) {
    case MINE_NOMARK:
        /*
         * If we've used all the flags don't plant any more, this
         * should be an indication to the player that they have made
         * a mistake.
         */
        if (mfield->flag_count == mfield->mcount) {
            if (mfield->use_question_marks) {
                mfield->mines[c].marked = MINE_QUESTION;
            }
            break;
        }
        mfield->mines[c].marked = MINE_MARKED;
        mfield->flag_count++;
        break;
    case MINE_MARKED:
        if (mfield->use_question_marks) {
            mfield->mines[c].marked = MINE_QUESTION;
        } else {
            mfield->mines[c].marked = MINE_NOMARK;
        }
        mfield->flag_count--;
        break;
    case MINE_QUESTION:
        mfield->mines[c].marked = MINE_NOMARK;
        break;
    default:
        /* better not get here! */
        break;
    }

    g_signal_emit(GTK_OBJECT(mfield), minefield_signals[MARKS_CHANGED_SIGNAL], 0, NULL);
}

static void
gtk_minefield_multi_press(GtkMineField * mfield, guint x, guint y, gint c) {
    guint i;
    gint nx, ny, c2;

    for (i = 0; i < 8; i++) {
        nx = x + neighbour_map[i].x;
        ny = y + neighbour_map[i].y;
        if ((c2 = cell_idx(mfield, nx, ny)) == -1)
            continue;
        if (mfield->mines[c2].marked != MINE_MARKED && !mfield->mines[c2].shown) {
            mfield->mines[c2].down = 1;
            gtk_mine_draw(mfield, nx, ny);
        }
    }
    mfield->multi_mode = 1;
}

static void
gtk_minefield_multi_release(GtkMineField * mfield, guint x, guint y, guint c, guint really) {
    gint n, nx, ny, i, c2;
    guint lose = 0;

    g_return_if_fail(c > 0);

    mfield->multi_mode = 0;

    n = 0;
    for (i = 0; i < 8; i++) {
        nx = x + neighbour_map[i].x;
        ny = y + neighbour_map[i].y;
        if ((c2 = cell_idx(mfield, nx, ny)) == -1)
            continue;
        if (mfield->mines[c2].marked == MINE_MARKED)
            n++;
    }
    if (mfield->mines[c].neighbours != (guint)n || mfield->mines[c].marked == MINE_MARKED || !mfield->mines[c].shown)
        really = 0;

    for (i = 0; i < 8; i++) {
        nx = x + neighbour_map[i].x;
        ny = y + neighbour_map[i].y;
        if ((c2 = cell_idx(mfield, nx, ny)) == -1)
            continue;
        if (mfield->mines[c2].down) {
            mfield->mines[c2].down = 0;
            if (really && (mfield->mines[c2].shown == 0)) {
                mfield->mines[c2].shown = 1;
                mfield->shown++;
                if (mfield->mines[c2].mined == 1) {
                    lose = 1;
                }
            }
            gtk_mine_draw(mfield, nx, ny);
        }
    }
    if (lose) {
        gtk_minefield_lose(mfield);
    } else if (really) {
        gtk_minefield_check_field(mfield, x, y);
    }
}

static gint
gtk_minefield_motion_notify(GtkWidget * widget, GdkEventMotion * event) {
    GtkMineField *mfield;
    guint x, y;
    gint c;
    guint multi;
    guint minesize;

    g_return_val_if_fail(widget != NULL, 0);
    g_return_val_if_fail(GTK_IS_MINEFIELD(widget), 0);
    g_return_val_if_fail(event != NULL, 0);

    mfield = GTK_MINEFIELD(widget);

    minesize = mfield->minesize;

    if (mfield->lose || mfield->win)
        return FALSE;

    if (mfield->bdown[0] || mfield->bdown[1]) {
        x = event->x / minesize;
        y = event->y / minesize;

        c = cell_idx(mfield, x, y);
        if (c == -1)
            return 0;

        if (c != mfield->cdown) {
            mfield->mines[mfield->cdown].down = 0;
            gtk_mine_draw(mfield, mfield->cdownx, mfield->cdowny);

            if (mfield->multi_mode)
                gtk_minefield_multi_release(mfield, mfield->cdownx, mfield->cdowny, mfield->cdown, 0);
            mfield->cdownx = x;
            mfield->cdowny = y;
            mfield->cdown = c;
            mfield->mines[c].down = 1;
            gtk_mine_draw(mfield, x, y);

            multi = (mfield->action == MAYBE_SHOW_ACTION) && mfield->mines[c].shown;

            if (multi)
                gtk_minefield_multi_press(mfield, x, y, c);
        }
    }
    return FALSE;
}

static gint
gtk_minefield_button_press(GtkWidget * widget, GdkEventButton * event) {
    GtkMineField *mfield;
    guint x, y;
    gint c;
    guint minesize;

    g_return_val_if_fail(widget != NULL, 0);
    g_return_val_if_fail(GTK_IS_MINEFIELD(widget), 0);
    g_return_val_if_fail(event != NULL, 0);

    mfield = GTK_MINEFIELD(widget);

    minesize = mfield->minesize;

    if (mfield->lose || mfield->win)
        return FALSE;

    if (event->button <= 3 && !mfield->bdown[1]) {
        /*
         * Translate mouse coordinates to minefield coordinates and
         * do some sanity checking.
         */
        x = event->x / minesize;
        y = event->y / minesize;
        c = cell_idx(mfield, x, y);
        if (c == -1)
            return FALSE;

        /*
         * If this is the first button pressed (on a cell), record
         * where it was pressed.
         */
        if (!mfield->bdown[0] && !mfield->bdown[1] && !mfield->bdown[2]) {
            mfield->cdownx = x;
            mfield->cdowny = y;
            mfield->cdown = c;
            mfield->mines[c].down = 1;
        }
        mfield->bdown[event->button - 1]++;

        gtk_mine_draw(mfield, x, y);

        /*
         * Determine what action to do. Normally this is left button
         * = show, middle = clear and right = flag. Unfortunately we
         * have to detect left+right because MS Minesweeper did this
         * and some people will be used to it. As well as that left +
         * shift is also clear for people with two button mice and
         * less dexterity. In addition we also want left = clear when
         * that is the only reasonable action (i.e. we click on a
         * cleared square) since this makes it even easier for
         * two-button mice, but we didn't think of it soon enough not
         * to have to worry about all the extra legacy crap.
         */
        switch (event->button) {
        case 1:
            mfield->action = MAYBE_SHOW_ACTION;
            if ((event->state & GDK_SHIFT_MASK) || (mfield->bdown[2]))
                mfield->action = CLEAR_ACTION;
            break;
        case 2:
            mfield->action = CLEAR_ACTION;
            break;
        case 3:
            mfield->action = FLAG_ACTION;
            if (mfield->bdown[0])
                mfield->action = CLEAR_ACTION;
            break;
        }

        /*
         * Now actually do the actions. Most of the real work is done
         * in the button_release handler.
         */
        if ((mfield->action == CLEAR_ACTION) ||
            ((mfield->action == MAYBE_SHOW_ACTION) && mfield->mines[c].shown)) {
            gtk_minefield_multi_press(mfield, x, y, c);
        } else if (mfield->action == FLAG_ACTION && mfield->bdown[2] == 1) {
            gtk_minefield_toggle_mark(mfield, x, y);
            gtk_mine_draw(mfield, x, y);
        }
        if (mfield->action != FLAG_ACTION) {
            g_signal_emit(GTK_OBJECT(mfield), minefield_signals[LOOK_SIGNAL], 0, NULL);
        }
    }
    return FALSE;
}

void new_game(void);

static gint
gtk_minefield_button_release(GtkWidget * widget, GdkEventButton * event) {
    GtkMineField *mfield;

    g_return_val_if_fail(widget != NULL, FALSE);
    g_return_val_if_fail(GTK_IS_MINEFIELD(widget), FALSE);
    g_return_val_if_fail(event != NULL, FALSE);

    mfield = GTK_MINEFIELD(widget);

    if (mfield->lose || mfield->win) {
        new_game();
        return FALSE;
    }

    if (mfield->action == MAYBE_SHOW_ACTION)
        mfield->action = mfield->mines[mfield->cdown].shown ? CLEAR_ACTION : SHOW_ACTION;

    if (event->button <= 3 && mfield->bdown[event->button - 1]) {
        switch (mfield->action) {
        case SHOW_ACTION:
            gtk_minefield_show(mfield, mfield->cdownx, mfield->cdowny);
            break;
        case CLEAR_ACTION:
            gtk_minefield_multi_release(mfield, mfield->cdownx, mfield->cdowny, mfield->cdown, 1);
            break;
        }
        if (!mfield->lose && !mfield->win) {
            g_signal_emit(GTK_OBJECT(mfield), minefield_signals[UNLOOK_SIGNAL], 0, NULL);
        }
        mfield->mines[mfield->cdown].down = 0;
        mfield->action = NO_ACTION;
        mfield->bdown[event->button - 1] = 0;
        gtk_mine_draw(mfield, mfield->cdownx, mfield->cdowny);
    }
    return FALSE;
}

static void
gtk_minefield_class_init(GtkMineFieldClass * class) {
    GtkWidgetClass *widget_class = GTK_WIDGET_CLASS(class);
    GtkObjectClass *object_class = GTK_OBJECT_CLASS(class);

    minefield_parent_class = gtk_type_class(gtk_widget_get_type());

    widget_class->realize = gtk_minefield_realize;
    widget_class->unrealize = gtk_minefield_unrealize;
    widget_class->size_allocate = gtk_minefield_size_allocate;
    widget_class->size_request = gtk_minefield_size_request;
    widget_class->expose_event = gtk_minefield_expose;
    widget_class->button_press_event = gtk_minefield_button_press;
    widget_class->button_release_event = gtk_minefield_button_release;
    widget_class->motion_notify_event = gtk_minefield_motion_notify;

    class->marks_changed = NULL;
    class->explode = NULL;
    class->look = NULL;
    class->unlook = NULL;
    class->win = NULL;

    minefield_signals[MARKS_CHANGED_SIGNAL] =
     g_signal_new("marks_changed",
              G_OBJECT_CLASS_TYPE(object_class),
              G_SIGNAL_RUN_FIRST,
              G_STRUCT_OFFSET(GtkMineFieldClass, marks_changed),
              NULL, NULL, g_cclosure_marshal_VOID__VOID, G_TYPE_NONE, 0);

    minefield_signals[EXPLODE_SIGNAL] =
     g_signal_new("explode",
              G_OBJECT_CLASS_TYPE(object_class),
              G_SIGNAL_RUN_FIRST,
              G_STRUCT_OFFSET(GtkMineFieldClass, explode),
              NULL, NULL, g_cclosure_marshal_VOID__VOID, G_TYPE_NONE, 0);
    minefield_signals[LOOK_SIGNAL] =
     g_signal_new("look",
              G_OBJECT_CLASS_TYPE(object_class),
              G_SIGNAL_RUN_FIRST,
              G_STRUCT_OFFSET(GtkMineFieldClass, look),
              NULL, NULL, g_cclosure_marshal_VOID__VOID, G_TYPE_NONE, 0);
    minefield_signals[UNLOOK_SIGNAL] =
     g_signal_new("unlook",
              G_OBJECT_CLASS_TYPE(object_class),
              G_SIGNAL_RUN_FIRST,
              G_STRUCT_OFFSET(GtkMineFieldClass, unlook),
              NULL, NULL, g_cclosure_marshal_VOID__VOID, G_TYPE_NONE, 0);
    minefield_signals[WIN_SIGNAL] =
     g_signal_new("win",
              G_OBJECT_CLASS_TYPE(object_class),
              G_SIGNAL_RUN_FIRST,
              G_STRUCT_OFFSET(GtkMineFieldClass, win),
              NULL, NULL, g_cclosure_marshal_VOID__VOID, G_TYPE_NONE, 0);
    minefield_signals[HINT_SIGNAL] =
     g_signal_new("hint-used",
              G_OBJECT_CLASS_TYPE(object_class),
              G_SIGNAL_RUN_FIRST,
              G_STRUCT_OFFSET(GtkMineFieldClass, hint_used),
              NULL, NULL, g_cclosure_marshal_VOID__VOID, G_TYPE_NONE, 0);

}

static void
gtk_minefield_init(GtkMineField * mfield) {
    mfield->xsize = 0;
    mfield->ysize = 0;
    mfield->mines = NULL;
    mfield->started = FALSE;
    mfield->cdown = -1;
    mfield->action = NO_ACTION;

    mfield->flag.preimage = NULL;
    mfield->mine.preimage = NULL;
    mfield->question.preimage = NULL;
    mfield->bang.preimage = NULL;
    mfield->grand = g_rand_new();
    mfield->thick_line = NULL;
}

void
gtk_minefield_set_size(GtkMineField * mfield, guint xsize, guint ysize) {
    g_return_if_fail(mfield != NULL);
    g_return_if_fail(GTK_IS_MINEFIELD(mfield));

    if ((mfield->xsize == xsize) && (mfield->ysize == ysize))
        return;

    mfield->mines = g_realloc(mfield->mines, sizeof(mine) * xsize * ysize);

    mfield->xsize = xsize;
    mfield->ysize = ysize;

    if (GTK_WIDGET_VISIBLE(mfield)) {
        gtk_widget_queue_resize(GTK_WIDGET(mfield));
    }
}

GtkWidget *
gtk_minefield_new(void) {
    return GTK_WIDGET(g_object_new(GTK_TYPE_MINEFIELD, NULL));
}

GType
gtk_minefield_get_type(void) {
    static GType minefield_type = 0;

    if (minefield_type == 0) {
        static const GTypeInfo minefield_info = {
            sizeof(GtkMineFieldClass),

            NULL,    /* base_init */
            NULL,    /* base_finalize */

            (GClassInitFunc) gtk_minefield_class_init,
            NULL,    /* class_finalize */
            NULL,    /* class_data */

            sizeof(GtkMineField),
            0,    /* n_preallocs */
            (GInstanceInitFunc) gtk_minefield_init,

            NULL,    /* value table */
        };

        minefield_type = g_type_register_static(GTK_TYPE_WIDGET, "GtkMineField", &minefield_info, 0);
    }
    return minefield_type;
}

void
gtk_minefield_restart(GtkMineField * mfield) {
    guint i;

    g_return_if_fail(mfield != NULL);
    g_return_if_fail(GTK_IS_MINEFIELD(mfield));

    mfield->flag_count = 0;
    mfield->shown = 0;
    mfield->lose = 0;
    mfield->win = 0;
    mfield->bdown[0] = 0;
    mfield->bdown[1] = 0;
    mfield->bdown[2] = 0;
    mfield->cdown = -1;
    mfield->multi_mode = 0;
    mfield->in_play = 0;

    for (i = 0; i < mfield->xsize * mfield->ysize; i++) {
        mfield->mines[i].marked = MINE_NOMARK;
        mfield->mines[i].mined = 0;
        mfield->mines[i].shown = 0;
        mfield->mines[i].down = 0;
    }

    if (mfield->started == FALSE)
        mfield->started = TRUE;
    else
        gtk_widget_queue_draw(GTK_WIDGET(mfield));
}

void
gtk_minefield_set_use_question_marks(GtkMineField * mfield, gboolean use_question_marks) {
    g_return_if_fail(mfield != NULL);
    g_return_if_fail(GTK_IS_MINEFIELD(mfield));

    mfield->use_question_marks = use_question_marks;
}

/*
 * Hunt for a hint to give the player. Revealed squares are handled here,
 * everything else is passed back up. The comments below detail the strategy
 * for revealing squares.
 */
gint
gtk_minefield_hint(GtkMineField * mfield) {
    gint i, x, y;
    gint a, c;
    mine *m;
    guint ncase1, ncase2, ncase3;
    guint *case1list, *case2list, *case3list;
    guint *case1ptr, *case2ptr, *case3ptr;
    gint size;
    gint retval;

    g_return_val_if_fail(mfield != NULL, MINEFIELD_HINT_NO_GAME);
    g_return_val_if_fail(GTK_IS_MINEFIELD(mfield), MINEFIELD_HINT_NO_GAME);
    if (!mfield->in_play)
        return MINEFIELD_HINT_NO_GAME;

    /*
     * We search for three cases:
     *
     * Case 1: we look for squares adjacent to both a mine and a revealed
     * square since these are most likely to help the player and resolve
     * ambiguous situations.
     *
     * Case 2: we look for squares that are adjacent to a mine (this will
     * only occur in the rare case that a square is completely encircled
     * by mines, but at that point this case is probably useful).
     *
     * Case 3: we look for any unrevealed square without a mine (as a
     * consequence of the previous cases this won't be adjacent to a
     * mine).
     */

    /*
     * This code is pretty diabolical, Yet it is perfectly logical, Is it
     * C ? Is it me ? Or is it just pathological ?
     */

    size = mfield->xsize * mfield->ysize;
    case1ptr = case1list = g_malloc(size * sizeof(guint));
    case2ptr = case2list = g_malloc(size * sizeof(guint));
    case3ptr = case3list = g_malloc(size * sizeof(guint));
    ncase1 = ncase2 = ncase3 = 0;

    for (i = 0; i < size; i++) {
        m = mfield->mines + i;
        if (!m->mined && !m->marked && !m->shown) {
            ncase3++;
            *case3ptr++ = i;
            if (m->neighbours > 0) {
                ncase2++;
                *case2ptr++ = i;
                x = i % mfield->xsize;
                y = i / mfield->ysize;
                for (a = 0; a < 8; a++) {
                    c = cell_idx(mfield, x + neighbour_map[a].x, y + neighbour_map[a].y);
                    if ((c != -1) && mfield->mines[c].shown) {
                        ncase1++;
                        *case1ptr++ = i;
                        break;
                    }
                }
            }
        }
    }

    if (ncase1 > 0) {
        a = g_rand_int_range(mfield->grand, 0, ncase1);
        i = case1list[a];
    } else if (ncase2 > 0) {
        a = g_rand_int_range(mfield->grand, 0, ncase2);
        i = case2list[a];
    } else if (ncase3 > 0) {
        a = g_rand_int_range(mfield->grand, 0, ncase3);
        i = case3list[a];
    } else {
        retval = MINEFIELD_HINT_ALL_MINES;
        goto cleanup;
    }

    x = i % mfield->xsize;
    y = i / mfield->xsize;

    /*
     * Makes sure that the program knows about the successful hint before
     * a possible win.
     */
    g_signal_emit(GTK_OBJECT(mfield), minefield_signals[HINT_SIGNAL], 0, NULL);
    gtk_minefield_show(mfield, x, y);
    gtk_mine_draw(mfield, x, y);
    retval = MINEFIELD_HINT_ACCEPTED;

      cleanup:
    g_free(case1list);
    g_free(case2list);
    g_free(case3list);

    return retval;
}

static GtkLabelClass *clock_parent_class = NULL;

static void
games_clock_finalize(GObject * object) {
    GamesClock *clock;

    g_return_if_fail(object && GAMES_IS_CLOCK(object));

    clock = GAMES_CLOCK(object);

    if (clock->timer_id != (guint)-1) {
        g_source_remove(clock->timer_id);
        clock->timer_id = (guint)-1;
    }

    G_OBJECT_CLASS(clock_parent_class)->finalize(object);
}

static void
games_clock_class_init(GamesClockClass * klass) {
    GObjectClass *object_class = (GObjectClass *) klass;

    object_class->finalize = games_clock_finalize;

    clock_parent_class = g_type_class_peek_parent(klass);
}

static void
games_clock_instance_init(GamesClock * clock) {
    clock->timer_id = (guint)-1;
    clock->seconds = 0;

    gtk_label_set_text(GTK_LABEL(clock), "00:00:00");
}

GType
games_clock_get_type(void) {
    static GType type = 0;

    if (!type) {
        GTypeInfo info = {
            sizeof(GamesClockClass),
            NULL,
            NULL,
            (GClassInitFunc) games_clock_class_init,
            NULL,
            NULL,
            sizeof(GamesClock),
            0,
            (GInstanceInitFunc) games_clock_instance_init,
            NULL,
        };

        type = g_type_register_static(GTK_TYPE_LABEL, "GamesClock", &info, 0);
    }

    return type;
}

GtkWidget *
games_clock_new(void) {
    GamesClock *clock;

    clock = g_object_new(games_clock_get_type(), NULL);

    return GTK_WIDGET(clock);
}

static void
clock_paint(GamesClock * clock) {
    char *string;
    int secs;
    int mins;
    int hours;

    g_return_if_fail(clock && GAMES_IS_CLOCK(clock));

    hours = clock->seconds / 3600;
    secs = clock->seconds - hours * 3600;
    mins = secs / 60;
    secs = secs - mins * 60;

    string = g_strdup_printf("%.2d:%.2d:%.2d", hours, mins, secs);

    gtk_label_set_text(GTK_LABEL(clock), string);

    g_free(string);
}

static gboolean
games_clock_update(GamesClock * clock) {
    g_return_val_if_fail(clock && GAMES_IS_CLOCK(clock), FALSE);

    clock->seconds++;

    clock_paint(clock);

    return TRUE;
}

void
games_clock_start(GamesClock * clock) {
    g_return_if_fail(clock && GAMES_IS_CLOCK(clock));

    if (clock->timer_id != (guint)-1)
        return;

    clock->timer_id = g_timeout_add(1000, (GSourceFunc) games_clock_update, clock);
}

void
games_clock_stop(GamesClock * clock) {
    g_return_if_fail(clock && GAMES_IS_CLOCK(clock));

    if (clock->timer_id == (guint)-1)
        return;

    g_source_remove(clock->timer_id);
    clock->timer_id = -1;
    clock->stopped = clock->seconds;
}

void
games_clock_set_seconds(GamesClock * clock, time_t seconds) {
    g_return_if_fail(clock && GAMES_IS_CLOCK(clock));

    clock->seconds = seconds;
    clock_paint(clock);
}

time_t
games_clock_get_seconds(GamesClock * clock) {
    g_return_val_if_fail(clock && GAMES_IS_CLOCK(clock), 0);

    return clock->seconds;
}

void
games_clock_add_seconds(GamesClock * clock, time_t seconds) {
    g_return_if_fail(clock && GAMES_IS_CLOCK(clock));

    clock->seconds += seconds;
    clock_paint(clock);
}

#define DEFAULT_LABEL_SPACING       6
#define DEFAULT_LABEL_BOLD          TRUE

#define GAMES_FRAME_INDENT_KEY       "games-frame-indent"
#define GAMES_FRAME_IN_EXPANDER_KEY  "games-frame-in-expander"

static void games_frame_class_init(GamesFrameClass * klass);
static void games_frame_init(GamesFrame * frame);

static void games_frame_size_request(GtkWidget * widget, GtkRequisition * requisition);
static void games_frame_size_allocate(GtkWidget * widget, GtkAllocation * allocation);
static void games_frame_child_allocate(GtkFrame * frame, GtkAllocation * allocation);
static void games_frame_style_set(GtkWidget * widget, GtkStyle * previous);
static gboolean games_frame_expose_event(GtkWidget * widget, GdkEventExpose * event);
static void games_frame_label_widget_notify(GtkFrame * frame);
static gint games_frame_get_indent(GtkWidget * widget);
static gint games_frame_get_label_spacing(GtkFrame * frame);

static GtkVBoxClass *frame_parent_class = NULL;

G_DEFINE_TYPE(GamesFrame, games_frame, GTK_TYPE_FRAME)

static void
games_frame_class_init(GamesFrameClass * klass) {
    GtkWidgetClass *widget_class = GTK_WIDGET_CLASS(klass);
    GtkFrameClass *frame_class = GTK_FRAME_CLASS(klass);

    frame_parent_class = g_type_class_peek_parent(klass);

    widget_class->size_request = games_frame_size_request;
    widget_class->size_allocate = games_frame_size_allocate;
    widget_class->style_set = games_frame_style_set;
    widget_class->expose_event = games_frame_expose_event;

    frame_class->compute_child_allocation = games_frame_child_allocate;

    gtk_widget_class_install_style_property(widget_class,
                        g_param_spec_boolean("label-bold",
                                     NULL, NULL, DEFAULT_LABEL_BOLD, G_PARAM_READABLE));
    gtk_widget_class_install_style_property(widget_class,
                        g_param_spec_int("label-spacing",
                                 NULL, NULL,
                                 0, G_MAXINT, DEFAULT_LABEL_SPACING, G_PARAM_READABLE));
}

static void
games_frame_init(GamesFrame * frame) {
    g_signal_connect(frame, "notify::label-widget", G_CALLBACK(games_frame_label_widget_notify), NULL);
}

static void
games_frame_size_request(GtkWidget * widget, GtkRequisition * requisition) {
    GtkFrame *frame = GTK_FRAME(widget);
    GtkBin *bin = GTK_BIN(widget);
    GtkRequisition child_requisition;

    if (frame->label_widget && GTK_WIDGET_VISIBLE(frame->label_widget)) {
        gtk_widget_size_request(frame->label_widget, requisition);
    } else {
        requisition->width = 0;
        requisition->height = 0;
    }

    requisition->height += games_frame_get_label_spacing(frame);

    if (bin->child && GTK_WIDGET_VISIBLE(bin->child)) {
        gint indent = games_frame_get_indent(widget);

        gtk_widget_size_request(bin->child, &child_requisition);

        requisition->width = MAX(requisition->width, child_requisition.width + indent);
        requisition->height += child_requisition.height;
    }

    requisition->width += 2 * GTK_CONTAINER(widget)->border_width;
    requisition->height += 2 * GTK_CONTAINER(widget)->border_width;
}

static void
games_frame_size_allocate(GtkWidget * widget, GtkAllocation * allocation) {
    GtkFrame *frame = GTK_FRAME(widget);
    GtkBin *bin = GTK_BIN(widget);

    widget->allocation = *allocation;

    games_frame_child_allocate(frame, &frame->child_allocation);

    if (bin->child && GTK_WIDGET_VISIBLE(bin->child))
        gtk_widget_size_allocate(bin->child, &frame->child_allocation);

    if (frame->label_widget && GTK_WIDGET_VISIBLE(frame->label_widget)) {
        GtkAllocation label_allocation;
        GtkRequisition label_requisition;
        gint border = GTK_CONTAINER(widget)->border_width;

        gtk_widget_get_child_requisition(frame->label_widget, &label_requisition);

        label_allocation.x = allocation->x + border;
        label_allocation.y = allocation->y + border;
        label_allocation.width = MAX(label_requisition.width, allocation->width - 2 * border);
        label_allocation.height = label_requisition.height;

        gtk_widget_size_allocate(frame->label_widget, &label_allocation);
    }
}

static void
games_frame_child_allocate(GtkFrame * frame, GtkAllocation * child_allocation) {
    GtkWidget *widget = GTK_WIDGET(frame);
    GtkAllocation *allocation = &widget->allocation;
    gint border = GTK_CONTAINER(frame)->border_width;
    gint spacing = 0;
    gint indent = games_frame_get_indent(widget);

    if (frame->label_widget && GTK_WIDGET_VISIBLE(frame->label_widget)) {
        GtkRequisition child_requisition;

        gtk_widget_get_child_requisition(frame->label_widget, &child_requisition);
        spacing += child_requisition.height;
    }

    spacing += games_frame_get_label_spacing(frame);

    if (gtk_widget_get_direction(widget) == GTK_TEXT_DIR_LTR)
        child_allocation->x = border + indent;
    else
        child_allocation->x = border;

    child_allocation->y = border + spacing;
    child_allocation->width = MAX(1, allocation->width - 2 * border - indent);
    child_allocation->height = MAX(1, allocation->height - child_allocation->y - border);

    child_allocation->x += allocation->x;
    child_allocation->y += allocation->y;
}

static void
games_frame_style_set(GtkWidget * widget, GtkStyle * previous) {
    /*  font changes invalidate the indentation  */
    g_object_set_data(G_OBJECT(widget), GAMES_FRAME_INDENT_KEY, NULL);

    /*  for "label_bold"  */
    games_frame_label_widget_notify(GTK_FRAME(widget));
}

static gboolean
games_frame_expose_event(GtkWidget * widget, GdkEventExpose * event) {
    if (GTK_WIDGET_DRAWABLE(widget)) {
        GtkWidgetClass *widget_class = g_type_class_peek_parent(frame_parent_class);

        return widget_class->expose_event(widget, event);
    }

    return FALSE;
}

static void
games_frame_label_widget_notify(GtkFrame * frame) {
    if (frame->label_widget) {
        GtkLabel *label = NULL;

        if (GTK_IS_LABEL(frame->label_widget)) {
            label = GTK_LABEL(frame->label_widget);

            gtk_misc_set_alignment(GTK_MISC(label), frame->label_xalign, frame->label_yalign);
        } else if (GTK_IS_BIN(frame->label_widget)) {
            GtkWidget *child = gtk_bin_get_child(GTK_BIN(frame->label_widget));

            if (GTK_IS_LABEL(child))
                label = GTK_LABEL(child);
        }

        if (label) {
            PangoAttrList *attrs = pango_attr_list_new();
            PangoAttribute *attr;
            gboolean bold;

            gtk_widget_style_get(GTK_WIDGET(frame), "label_bold", &bold, NULL);

            attr = pango_attr_weight_new(bold ? PANGO_WEIGHT_BOLD : PANGO_WEIGHT_NORMAL);
            attr->start_index = 0;
            attr->end_index = -1;
            pango_attr_list_insert(attrs, attr);

            gtk_label_set_attributes(label, attrs);

            pango_attr_list_unref(attrs);
        }
    }
}

static gint
games_frame_get_indent(GtkWidget * widget) {
    gint width = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(widget),
                               GAMES_FRAME_INDENT_KEY));

    if (!width) {
        PangoLayout *layout;

        /*  the HIG suggests to use four spaces so do just that  */
        layout = gtk_widget_create_pango_layout(widget, "    ");
        pango_layout_get_pixel_size(layout, &width, NULL);
        g_object_unref(layout);

        g_object_set_data(G_OBJECT(widget), GAMES_FRAME_INDENT_KEY, GINT_TO_POINTER(width));
    }

    return width;
}

static gint
games_frame_get_label_spacing(GtkFrame * frame) {
    gint spacing = 0;

    if ((frame->label_widget && GTK_WIDGET_VISIBLE(frame->label_widget)) ||
        (g_object_get_data(G_OBJECT(frame), GAMES_FRAME_IN_EXPANDER_KEY))) {
        gtk_widget_style_get(GTK_WIDGET(frame), "label_spacing", &spacing, NULL);
    }

    return spacing;
}

/**
 * games_frame_new:
 * @label: text to set as the frame's title label (or %NULL for no title)
 *
 * Creates a #GamesFrame widget. A #GamesFrame is a HIG-compliant
 * variant of #GtkFrame. It doesn't render a frame at all but
 * otherwise behaves like a frame. The frame's title is rendered in
 * bold and the frame content is indented as suggested by the GNOME 
 * HIG (see http://developer.gnome.org/projects/gup/hig/).
 *
 * Return value: a new #GamesFrame widget
 *
 * Since: GNOME-GAMES 2.11
 **/
GtkWidget *
games_frame_new(const gchar * label) {
    GtkWidget *frame;
    gboolean expander = FALSE;

    /*  somewhat hackish, should perhaps be an object property of GamesFrame  */
    if (label && strcmp(label, "<expander>") == 0) {
        expander = TRUE;
        label = NULL;
    }

    frame = g_object_new(GAMES_TYPE_FRAME, "label", label, NULL);

    if (expander)
        g_object_set_data(G_OBJECT(frame), GAMES_FRAME_IN_EXPANDER_KEY, (gpointer) TRUE);

    return frame;
}

void
games_frame_set_label(GamesFrame * frame, const gchar * label) {
    gchar *markup;
    GtkWidget *child;

    g_return_if_fail(GTK_IS_FRAME(frame));

    if (!label) {
        gtk_frame_set_label_widget(GTK_FRAME(frame), NULL);
    } else {
        markup = g_strdup_printf("<span weight=\"bold\">%s</span>", label);
        child = gtk_label_new(markup);
        g_free(markup);
        gtk_label_set_use_markup(GTK_LABEL(child), TRUE);
        gtk_misc_set_alignment(GTK_MISC(child), 0, 0.5);
        gtk_widget_show(child);
        gtk_frame_set_label_widget(GTK_FRAME(frame), child);
    }
}

/* Limits for various minefield properties */
#define XSIZE_MIN 4
#define XSIZE_MAX 100
#define YSIZE_MIN 4
#define YSIZE_MAX 100
#define WIDTH_DEFAULT  300
#define HEIGHT_DEFAULT 300

static GtkWidget *mfield;
static GtkWidget *resume_container;
static GtkWidget *mfield_container;
GtkWidget *window;
GtkWidget *flabel;
GtkWidget *mentry;
GtkWidget *cframe;
GtkWidget *clk;
gint ysize = -1, xsize = -1;
gint nmines = -1;
gint fsize = -1;

static void
quit_game(void) {
    gint width, height;
    gtk_window_get_size(GTK_WINDOW(window), &width, &height);
    gtk_main_quit();
}

static void
set_flabel(GtkMineField * mfield) {
    char *val;

    val = g_strdup_printf("Flags: %d/%d", mfield->flag_count, mfield->mcount);
    gtk_label_set_text(GTK_LABEL(flabel), val);
    g_free(val);
}

void
new_game(void) {
    gint width, height;
    gint x, y;
    static gint size_table[3][3] = { {8, 8, 10}, {16, 16, 40}, {30, 16, 99} };
    GtkMineField *mf = GTK_MINEFIELD(mfield);

    games_clock_stop(GAMES_CLOCK(clk));
    games_clock_set_seconds(GAMES_CLOCK(clk), 0);

    /*
     * get window size and mine square size (gtk_minefield_restart() may
     * change it)
     */
    gtk_window_get_size(GTK_WINDOW(window), &width, &height);

    if (fsize == 3) {
        x = xsize;
        y = ysize;
        mf->mcount = nmines;
    } else {
        x = size_table[fsize][0];
        y = size_table[fsize][1];
        mf->mcount = size_table[fsize][2];
    }
    gtk_minefield_set_size(GTK_MINEFIELD(mfield), x, y);
    gtk_minefield_restart(GTK_MINEFIELD(mfield));

    set_flabel(GTK_MINEFIELD(mfield));

    gtk_widget_hide(resume_container);
    gtk_widget_show(mfield_container);
}

static void
bs(GtkWidget * w, GdkEventKey * e, gpointer d) {
    switch (e->keyval) {
    case GDK_Escape:
        quit_game();
        break;
    case GDK_space:
    case GDK_n:
        new_game();
        break;
    }
}

static void
marks_changed(GtkWidget * widget, gpointer data) {
    set_flabel(GTK_MINEFIELD(widget));

    games_clock_start(GAMES_CLOCK(clk));
}

static void
lose_game(GtkWidget * widget, gpointer data) {
    games_clock_stop(GAMES_CLOCK(clk));
}

static void
win_game(GtkWidget * widget, gpointer data) {
    games_clock_stop(GAMES_CLOCK(clk));
    printf("score: %d\n", (int)GAMES_CLOCK(clk)->stopped);
}

static void
look_cell(GtkWidget * widget, gpointer data) {
    games_clock_start(GAMES_CLOCK(clk));
}

static void
unlook_cell(GtkWidget * widget, gpointer data) {
}

static void
verify_ranges(void) {
    xsize = CLAMP(xsize, XSIZE_MIN, XSIZE_MAX);
    ysize = CLAMP(ysize, YSIZE_MIN, YSIZE_MAX);
    nmines = CLAMP(nmines, 1, xsize * ysize - 9);
    fsize = CLAMP(fsize, 0, 3);
}

static int xpos = -1, ypos = -1;

int
main(int argc, char *argv[]) {
    GtkWidget *all_boxes;
    GtkWidget *status_box;
    GtkWidget *buttotable;
    GtkWidget *box;
    GtkWidget *label;

    gint width = 0;
    gint height = 0;

    if (argc > 1) {
        fsize = atoi(argv[1]);
    } else {
        fsize = 1;
    }

    gtk_init(&argc, &argv);
    if (xsize == -1)
        xsize = 14;
    if (ysize == -1)
        ysize = 14;
    if (nmines == -1)
        nmines = 40;
    if (fsize == -1)
        fsize = 1;
    width = width > 0 ? width : WIDTH_DEFAULT;
    height = height > 0 ? height : HEIGHT_DEFAULT;

    verify_ranges();

    /*
     * This is evil, but the normal button focus indicator interferes
     * with the face (but we still want the button to be the default).
     */

    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);

    gtk_window_set_default_size(GTK_WINDOW(window), width, height);
    gtk_window_set_resizable(GTK_WINDOW(window), TRUE);

    g_signal_connect(G_OBJECT(window), "delete_event", G_CALLBACK(quit_game), NULL);
    g_signal_connect(G_OBJECT(window), "key-press-event", G_CALLBACK(bs), NULL);

    all_boxes = gtk_vbox_new(FALSE, 0);

    gtk_container_add(GTK_CONTAINER(window), all_boxes);

    buttotable = gtk_table_new(1, 3, FALSE);
    gtk_box_pack_end(GTK_BOX(all_boxes), buttotable, TRUE, TRUE, 0);

    box = gtk_vbox_new(FALSE, 0);
    gtk_table_attach_defaults(GTK_TABLE(buttotable), box, 1, 2, 1, 2);

    gtk_box_pack_start(GTK_BOX(box), gtk_hseparator_new(), FALSE, FALSE, 0);

    mfield = gtk_minefield_new();

    /*
     * These next two widgets are created as alignments, but it's more
     * important to know that these are containers, hence the names.
     */
    mfield_container = gtk_alignment_new(0.5, 0.5, 1.0, 1.0);
    gtk_container_add(GTK_CONTAINER(mfield_container), mfield);
    gtk_box_pack_start(GTK_BOX(box), mfield_container, TRUE, TRUE, 0);

    resume_container = gtk_alignment_new(0.5, 0.5, 0.0, 0.0);
    gtk_box_pack_start(GTK_BOX(box), resume_container, TRUE, TRUE, 0);

    g_signal_connect(G_OBJECT(mfield), "marks_changed", G_CALLBACK(marks_changed), NULL);
    g_signal_connect(G_OBJECT(mfield), "explode", G_CALLBACK(lose_game), NULL);
    g_signal_connect(G_OBJECT(mfield), "win", G_CALLBACK(win_game), NULL);
    g_signal_connect(G_OBJECT(mfield), "look", G_CALLBACK(look_cell), NULL);
    g_signal_connect(G_OBJECT(mfield), "unlook", G_CALLBACK(unlook_cell), NULL);

    gtk_box_pack_start(GTK_BOX(box), gtk_hseparator_new(), FALSE, FALSE, 0);

    status_box = gtk_hbox_new(TRUE, 0);
    gtk_box_pack_start(GTK_BOX(box), status_box, FALSE, FALSE, FALSE);

    flabel = gtk_label_new("");
    gtk_box_pack_start(GTK_BOX(status_box), flabel, FALSE, FALSE, 0);

    box = gtk_hbox_new(FALSE, 0);
    label = gtk_label_new(("Time: "));
    gtk_box_pack_start(GTK_BOX(box), label, FALSE, FALSE, 0);

    clk = games_clock_new();
    gtk_box_pack_start(GTK_BOX(box), clk, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(status_box), box, FALSE, FALSE, 0);

    new_game();

    gtk_widget_show_all(window);

    /* Must be after the window has been created. */
    if (xpos >= 0 && ypos >= 0)
        gdk_window_move(GTK_WIDGET(window)->window, xpos, ypos);

    gtk_widget_hide(resume_container);
    gtk_main();

    return 0;
}
