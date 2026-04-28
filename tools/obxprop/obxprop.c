/*
 * obxprop - print X window properties, with UTF-8 strings decoded.
 *
 * This source is intentionally kept self-contained for distribution bundles.
 */

#include <glib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <X11/Xatom.h>
#include <X11/Xlib.h>
#include <X11/cursorfont.h>

static gint fail(const gchar *s)
{
    if (s) {
        fprintf(stderr, "%s\n", s);
    } else {
        fprintf(stderr,
                "Usage: obxprop [OPTIONS] [--] [PROPERTIES ...]\n\n"
                "Options:\n"
                "  --help             Display this help and exit\n"
                "  --display DISPLAY  Connect to this X display\n"
                "  --id ID            Show the properties for this window\n"
                "  --root             Show the properties for the root window\n");
    }
    return 1;
}

static Window parse_window_id(const gchar *s)
{
    gchar *end = NULL;
    unsigned long value;

    if (!s || !*s)
        return None;

    value = strtoul(s, &end, 0);
    if (!end || *end != '\0' || value == 0)
        return None;

    return (Window)value;
}

static Window find_client(Display *d, Window win)
{
    Window root_return, parent_return, *children = NULL;
    unsigned int nchildren = 0, i;
    Atom wm_state = XInternAtom(d, "WM_STATE", True);
    Atom ret_type = None;
    int ret_format = 0, res;
    unsigned long ret_items = 0, ret_bytesleft = 0;
    unsigned char *xdata = NULL;

    if (wm_state == None)
        return win;

    if (XQueryTree(d, win, &root_return, &parent_return, &children, &nchildren)) {
        for (i = 0; i < nchildren; ++i) {
            Window child = find_client(d, children[i]);
            if (child != None) {
                if (children)
                    XFree(children);
                return child;
            }
        }
    }
    if (children)
        XFree(children);

    res = XGetWindowProperty(d, win, wm_state, 0, 1, False, wm_state,
                             &ret_type, &ret_format, &ret_items,
                             &ret_bytesleft, &xdata);
    if (xdata)
        XFree(xdata);

    if (res != Success || ret_type == None || ret_items < 1)
        return None;

    return win;
}

static gboolean get_all(Display *d, Window win, Atom prop, Atom *type,
                        gint *size, guchar **data, guint *num)
{
    gboolean ret = FALSE;
    int res;
    unsigned char *xdata = NULL;
    unsigned long ret_items = 0, bytes_left = 0;

    *data = NULL;
    *num = 0;
    *type = None;
    *size = 0;

    res = XGetWindowProperty(d, win, prop, 0L, G_MAXLONG, False,
                             AnyPropertyType, type, size, &ret_items,
                             &bytes_left, &xdata);

    if (res == Success) {
        if (ret_items > 0 && *size > 0 && xdata) {
            guint i;
            *data = g_malloc(ret_items * ((guint)*size / 8));
            for (i = 0; i < ret_items; ++i) {
                switch (*size) {
                case 8:
                    (*data)[i] = xdata[i];
                    break;
                case 16:
                    ((guint16 *)*data)[i] = ((gushort *)xdata)[i];
                    break;
                case 32:
                    ((guint32 *)*data)[i] = ((gulong *)xdata)[i];
                    break;
                default:
                    g_assert_not_reached();
                }
            }
        }
        *num = (guint)ret_items;
        ret = TRUE;
    }

    if (xdata)
        XFree(xdata);

    return ret;
}

static GString *append_string(GString *before, const gchar *after, gboolean quote)
{
    const gchar *q = quote ? "\"" : "";
    if (!after)
        after = "";

    if (before)
        g_string_append_printf(before, ", %s%s%s", q, after, q);
    else
        before = g_string_new(NULL), g_string_append_printf(before, "%s%s%s", q, after, q);

    return before;
}

static GString *append_uint(GString *before, guint after)
{
    if (before)
        g_string_append_printf(before, ", %u", after);
    else
        before = g_string_new(NULL), g_string_append_printf(before, "%u", after);

    return before;
}

static gsize bounded_strlen(const gchar *s, gsize max)
{
    gsize i;
    for (i = 0; i < max && s[i] != '\0'; ++i)
        ;
    return i;
}

static gchar *read_strings(gchar *val, guint n, gboolean utf8)
{
    GSList *strs = NULL, *it;
    GString *ret = NULL;
    gchar *p;

    if (!val || n == 0)
        return NULL;

    p = val;
    while (p < val + n) {
        gsize remaining = (gsize)(n - (p - val));
        gsize len = bounded_strlen(p, remaining);
        strs = g_slist_append(strs, g_strndup(p, len));
        p += len + 1;
        if (len == remaining)
            break;
    }

    for (it = strs; it; it = g_slist_next(it)) {
        gchar *data = NULL;
        if (utf8) {
            data = g_utf8_validate((const gchar *)it->data, -1, NULL)
                ? g_strdup((const gchar *)it->data)
                : g_strdup("");
        } else {
            data = g_locale_to_utf8((const gchar *)it->data, -1, NULL, NULL, NULL);
            if (!data)
                data = g_strdup("");
        }
        ret = append_string(ret, data, TRUE);
        g_free(data);
    }

    while (strs) {
        g_free(strs->data);
        strs = g_slist_delete_link(strs, strs);
    }

    return ret ? g_string_free(ret, FALSE) : NULL;
}

static gchar *read_atoms(Display *d, guchar *val, guint n)
{
    GString *ret = NULL;
    guint i;

    for (i = 0; i < n; ++i) {
        gchar *name = XGetAtomName(d, ((guint32 *)val)[i]);
        ret = append_string(ret, name ? name : "None", FALSE);
        if (name)
            XFree(name);
    }

    return ret ? g_string_free(ret, FALSE) : NULL;
}

static gchar *read_numbers(guchar *val, guint n, guint size)
{
    GString *ret = NULL;
    guint i;

    for (i = 0; i < n; ++i) {
        switch (size) {
        case 8:
            ret = append_uint(ret, ((guint8 *)val)[i]);
            break;
        case 16:
            ret = append_uint(ret, ((guint16 *)val)[i]);
            break;
        case 32:
            ret = append_uint(ret, ((guint32 *)val)[i]);
            break;
        default:
            g_assert_not_reached();
        }
    }

    return ret ? g_string_free(ret, FALSE) : NULL;
}

static gboolean read_prop(Display *d, Window w, Atom prop, gchar **type, gchar **val)
{
    guchar *ret = NULL;
    guint nret = 0;
    gint size = 0;
    Atom ret_type = None;

    *type = NULL;
    *val = NULL;

    if (get_all(d, w, prop, &ret_type, &size, &ret, &nret)) {
        gchar *type_name = XGetAtomName(d, ret_type);
        *type = g_strdup(type_name ? type_name : "UNKNOWN");
        if (type_name)
            XFree(type_name);

        if (strcmp(*type, "STRING") == 0)
            *val = read_strings((gchar *)ret, nret, FALSE);
        else if (strcmp(*type, "UTF8_STRING") == 0)
            *val = read_strings((gchar *)ret, nret, TRUE);
        else if (strcmp(*type, "ATOM") == 0 && size == 32)
            *val = read_atoms(d, ret, nret);
        else if (ret)
            *val = read_numbers(ret, nret, (guint)size);

        g_free(ret);
        return TRUE;
    }

    return FALSE;
}

static gboolean wants_property(const gchar *name, int argc, char **argv)
{
    int i;

    if (argc == 0)
        return TRUE;

    for (i = 0; i < argc; ++i) {
        if (strcmp(name, argv[i]) == 0)
            return TRUE;
    }

    return FALSE;
}

static void show_properties(Display *d, Window w, int argc, char **argv)
{
    Atom *props;
    int i, n = 0;

    props = XListProperties(d, w, &n);
    if (!props)
        return;

    for (i = 0; i < n; ++i) {
        gchar *name = XGetAtomName(d, props[i]);
        gchar *type = NULL, *val = NULL;

        if (name && wants_property(name, argc, argv) && read_prop(d, w, props[i], &type, &val))
            g_print("%s(%s) = %s\n", name, type ? type : "UNKNOWN", val ? val : "");

        g_free(type);
        g_free(val);
        if (name)
            XFree(name);
    }

    XFree(props);
}

int main(int argc, char **argv)
{
    Display *d;
    Window id, userid = None;
    int i;
    char *dname = NULL;
    gboolean root = FALSE;

    for (i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--help") == 0) {
            return fail(NULL);
        } else if (strcmp(argv[i], "--root") == 0) {
            root = TRUE;
        } else if (strcmp(argv[i], "--id") == 0) {
            if (++i == argc)
                return fail(NULL);
            userid = parse_window_id(argv[i]);
            if (userid == None)
                return fail("Unable to parse argument to --id.");
        } else if (strcmp(argv[i], "--display") == 0) {
            if (++i == argc)
                return fail(NULL);
            dname = argv[i];
        } else if (strcmp(argv[i], "--") == 0) {
            ++i;
            break;
        } else if (*argv[i] != '-') {
            break;
        } else {
            return fail(NULL);
        }
    }

    d = XOpenDisplay(dname);
    if (!d)
        return fail("Unable to find an X display. Ensure you have permission to connect to the display.");

    if (root)
        userid = RootWindow(d, DefaultScreen(d));

    if (userid == None) {
        int grab;
        Cursor cursor = XCreateFontCursor(d, XC_crosshair);
        grab = XGrabPointer(d, RootWindow(d, DefaultScreen(d)), False,
                            ButtonPressMask, GrabModeAsync, GrabModeAsync,
                            None, cursor, CurrentTime);
        if (grab != GrabSuccess) {
            XFreeCursor(d, cursor);
            XCloseDisplay(d);
            return fail("Unable to grab the pointer device.");
        }

        for (;;) {
            XEvent ev;
            XNextEvent(d, &ev);
            if (ev.type == ButtonPress) {
                XUngrabPointer(d, CurrentTime);
                userid = ev.xbutton.subwindow;
                break;
            }
        }
        XFreeCursor(d, cursor);
        id = find_client(d, userid);
    } else {
        id = userid;
    }

    if (id == None) {
        XCloseDisplay(d);
        return fail("Unable to find window with the requested ID.");
    }

    show_properties(d, id, argc - i, &argv[i]);
    XCloseDisplay(d);
    return 0;
}
