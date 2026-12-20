#!/usr/bin/env python3
"""The PC2XB3 window. It runs the command line tool, so both do exactly the same."""
import json, os, queue, subprocess, sys, threading, tkinter as tk
from pathlib import Path
from tkinter import filedialog, messagebox, ttk
import pc2xb3

ROOT = pc2xb3.ROOT
CLI = [str(ROOT/'pc2xb3-cli.exe')] if pc2xb3.FROZEN else [sys.executable, '-u', str(ROOT/'pc2xb3.py')]
FOLDERS = (('pc', 'PC World at War', 'The folder with CoDWaW.exe, main and zone'),
           ('xbox', 'Xbox 360 World at War', 'The extracted game: default.xex, common.ff and so on'),
           ('codxe_patch', 'CodXe patch.ff', 'In the zone folder of the CodXe version that you play with, beside usermaps'),
           ('sdk', 'Xbox 360 SDK (optional)', "Needed for the map authors' own sounds"))


class App(tk.Tk):
    def __init__(self):
        super().__init__()
        self.title('PC2XB3 ' + pc2xb3.VERSION); self.geometry('760x600'); self.minsize(640, 480)
        self.lines = queue.Queue(); self.process = None; self.maps = {}; self.stopped = False
        pad = dict(padx=12, pady=6)
        self.setup = ttk.LabelFrame(self, text=' 1. Your games (once) '); self.setup.pack(fill='x', **pad)
        self.paths = {}
        for row, (key, label, hint) in enumerate(FOLDERS):
            ttk.Label(self.setup, text=label).grid(row=row, column=0, sticky='w', padx=8, pady=3)
            self.paths[key] = tk.StringVar()
            entry = ttk.Entry(self.setup, textvariable=self.paths[key]); entry.grid(row=row, column=1, sticky='ew', pady=3)
            ttk.Button(self.setup, text='Browse', command=lambda k=key: self.browse(k)).grid(row=row, column=2, padx=8, pady=3)
            entry.bind('<FocusIn>', lambda _, h=hint: self.say(h))
        self.setup.columnconfigure(1, weight=1)
        self.prepare = ttk.Button(self.setup, text='Set up', command=self.run_setup)
        self.prepare.grid(row=len(FOLDERS), column=1, sticky='e', pady=6)

        box = ttk.LabelFrame(self, text=' 2. Maps '); box.pack(fill='both', expand=True, **pad)
        bar = ttk.Frame(box); bar.pack(fill='x', padx=8, pady=6)
        self.add = ttk.Button(bar, text='Add maps...', command=self.add_maps); self.add.pack(side='left')
        ttk.Button(bar, text='Remove', command=self.remove).pack(side='left', padx=6)
        ttk.Button(bar, text='Open finished maps', command=self.open_output).pack(side='right')
        self.list = ttk.Treeview(box, columns=('state',), height=6, selectmode='extended')
        self.list.heading('#0', text='Map', anchor='w'); self.list.heading('state', text='Status', anchor='w')
        self.list.column('#0', width=380); self.list.column('state', width=240)
        self.list.pack(fill='both', expand=True, padx=8)
        self.log = tk.Text(box, height=7, state='disabled', wrap='word', font=('Consolas', 9), relief='flat'); self.log.pack(fill='x', padx=8, pady=6)

        foot = ttk.Frame(self); foot.pack(fill='x', **pad)
        self.status = ttk.Label(foot, text=''); self.status.pack(side='left')
        self.go = ttk.Button(foot, text='Convert', command=self.run_convert); self.go.pack(side='right')
        self.busy = ttk.Progressbar(foot, mode='indeterminate', length=160)
        self.protocol('WM_DELETE_WINDOW', self.close)
        self.load(); self.refresh(); self.after(100, self.poll)

    # ---- state
    def load(self):
        if pc2xb3.CONFIG.exists():
            for k, v in json.loads(pc2xb3.CONFIG.read_text('utf8')).items():
                if k in self.paths: self.paths[k].set(v)
        sdk = pc2xb3.find_sdk()
        if sdk: self.paths['sdk'].set(str(sdk))

    def refresh(self):
        ready, busy = pc2xb3.CONFIG.exists(), self.process is not None
        self.prepare.config(text='Set up again' if ready else 'Set up', state='disabled' if busy else 'normal')
        self.add.config(state='disabled' if busy else 'normal')
        self.go.config(text='Stop' if busy else 'Convert', command=self.stop if busy else self.run_convert,
                       state='normal' if busy or ready and self.maps else 'disabled')
        if busy: self.busy.pack(side='right', padx=12); self.busy.start(12)
        else: self.busy.stop(); self.busy.pack_forget()
        if not busy: self.say('Choose your game folders, then press Set up' if not ready else 'Add the mod folders of the maps you want to convert' if not self.maps else 'Ready')

    def say(self, text): self.status.config(text=text)

    def write(self, text):
        self.log.config(state='normal'); self.log.insert('end', text); self.log.see('end'); self.log.config(state='disabled')

    # ---- buttons
    def browse(self, key):
        path = filedialog.askopenfilename(filetypes=[('patch.ff', 'patch.ff')]) if key == 'codxe_patch' else filedialog.askdirectory()
        if not path: return
        self.paths[key].set(os.path.normpath(path))
        if key == 'xbox' and not self.paths['codxe_patch'].get():
            found = pc2xb3.find_patch(Path(path))
            if found: self.paths['codxe_patch'].set(str(found))

    def add_maps(self):
        path = filedialog.askdirectory(title='A mod folder, or a folder with several of them')
        if not path: return
        found = pc2xb3.maps_in(os.path.normpath(path))
        if not found: messagebox.showinfo('PC2XB3', 'No map .ff file was found in that folder.\n\nInstall or unpack the PC map first, then choose its mod folder.'); return
        for f in found:
            if f not in self.maps.values():
                self.maps[self.list.insert('', 'end', text=f'{pc2xb3.arena_title(f.parent, f.stem)}  ({f.stem})', values=('Waiting',))] = f
        self.refresh()

    def remove(self):
        if self.process: return
        for i in self.list.selection(): self.list.delete(i); del self.maps[i]
        self.refresh()

    def open_output(self):
        out = ROOT/'output'; out.mkdir(exist_ok=True)
        os.startfile(out) if os.name == 'nt' else subprocess.Popen(['xdg-open', str(out)])

    def run_setup(self):
        missing = [label for k, label, _ in FOLDERS if k in ('pc', 'xbox') and not self.paths[k].get()]
        if missing: messagebox.showinfo('PC2XB3', 'Choose a folder for: ' + ', '.join(missing)); return
        args = ['setup']
        for k, _, _ in FOLDERS:
            if self.paths[k].get(): args += ['--' + k.replace('_', '-'), self.paths[k].get()]
        self.start(args, lambda ok: self.say('Ready. Add the maps you want to convert' if ok else 'Setup did not finish. The reason is in the box above'))

    def run_convert(self):
        todo = [i for i in self.maps if self.list.set(i, 'state') != 'Done']; self.stopped = False
        def following(ok=None, done=None):
            if done: self.list.set(done, 'state', 'Done' if ok else 'Stopped' if self.stopped else 'Failed')
            if self.stopped or not todo:
                if done:
                    good = sum(self.list.set(i, 'state') == 'Done' for i in self.maps)
                    self.say(f'{good} of {len(self.maps)} maps are done. Copy their folders into CodXe\'s usermaps folder')
                return
            item = todo.pop(0); self.list.set(item, 'state', 'Converting'); self.list.see(item)
            self.start(['convert', str(self.maps[item])], lambda good: following(good, item), item)
        following()

    def stop(self):
        self.stopped = True
        if not self.process: return
        if os.name == 'nt': subprocess.run(['taskkill', '/T', '/F', '/PID', str(self.process.pid)], capture_output=True, creationflags=0x08000000)
        else: self.process.terminate()

    def close(self):
        if self.process and not messagebox.askokcancel('PC2XB3', 'Stop the conversion and close?'): return
        self.stop(); self.destroy()

    # ---- running the tool
    def start(self, args, done, item=None):
        self.process = subprocess.Popen(CLI + args, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, encoding='utf8', errors='replace',
                                        env=dict(os.environ, PYTHONUTF8='1'), creationflags=0x08000000 if os.name == 'nt' else 0)
        self.done, self.item = done, item; self.refresh(); self.say('Working. This takes a few minutes')
        def read(p):
            for line in p.stdout: self.lines.put(line)
            p.wait(); self.lines.put(p)
        threading.Thread(target=read, args=(self.process,), daemon=True).start()

    def poll(self):
        try:
            while True:
                line = self.lines.get_nowait()
                if isinstance(line, str):
                    self.write(line)
                    if self.item and line.startswith('  ') and line[2:3].isupper() and len(line) < 60 and ':' not in line: self.list.set(self.item, 'state', line.strip())
                else:
                    self.process = None; self.refresh(); self.done(line.returncode == 0)
        except queue.Empty: pass
        self.after(100, self.poll)


if __name__ == '__main__':
    if os.name == 'nt':
        import ctypes; ctypes.windll.shcore.SetProcessDpiAwareness(1)
    App().mainloop()
