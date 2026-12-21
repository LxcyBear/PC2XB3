"""Choosing several folders at once. Tk's own dialog takes one, so on Windows this uses the system dialog."""
import os


def choose(parent, title):
    """The folders the user picked, or an empty list."""
    if os.name == 'nt':
        try: return _windows(parent, title)
        except OSError: pass
    from tkinter import filedialog
    path = filedialog.askdirectory(parent=parent, title=title)
    return [path] if path else []


def _windows(parent, title):
    import ctypes, uuid
    from ctypes import POINTER, byref, c_void_p, c_wchar_p, c_ulong, c_int, HRESULT, WINFUNCTYPE
    ole = ctypes.OleDLL('ole32')

    def guid(text): return (ctypes.c_byte * 16).from_buffer_copy(uuid.UUID(text).bytes_le)

    def method(obj, index, *types):
        """Method number index of a COM object's interface, ready to call with the object first."""
        table = ctypes.cast(ctypes.cast(obj, POINTER(c_void_p))[0], POINTER(c_void_p))
        return WINFUNCTYPE(HRESULT, c_void_p, *types)(table[index])

    ole.CoInitializeEx(None, 2)
    dialog = c_void_p()
    ole.CoCreateInstance(guid('DC1C5A9C-E88A-4DDE-A5A1-60F82A20AEF7'), None, 1,
                         guid('D57C7288-D4AD-4768-BE02-9D969532D960'), byref(dialog))
    try:
        options = c_ulong()
        method(dialog, 10, POINTER(c_ulong))(dialog, byref(options))
        method(dialog, 9, c_ulong)(dialog, options.value | 0x20 | 0x40 | 0x200)   # folders, file system only, several
        method(dialog, 17, c_wchar_p)(dialog, title)
        try: method(dialog, 3, c_void_p)(dialog, parent.winfo_id() if parent else None)
        except OSError as e:
            if e.winerror in (-2147023673, 0x800704C7 - 2**32): return []          # cancelled
            raise
        items = c_void_p(); method(dialog, 27, POINTER(c_void_p))(dialog, byref(items))
        count = c_ulong(); method(items, 7, POINTER(c_ulong))(items, byref(count))
        paths = []
        for i in range(count.value):
            item = c_void_p(); method(items, 8, c_ulong, POINTER(c_void_p))(items, i, byref(item))
            name = c_wchar_p(); method(item, 5, c_int, POINTER(c_wchar_p))(item, 0x80058000 - 2**32, byref(name))
            paths.append(name.value); ole.CoTaskMemFree(name)
            method(item, 2)(item)
        method(items, 2)(items)
        return paths
    finally:
        method(dialog, 2)(dialog)
