#!/usr/bin/env python3
"""The PC2XB3 window. It runs the command line tool, so both do exactly the same."""
import base64, io, json, os, queue, subprocess, sys, threading, time, tkinter as tk
from pathlib import Path
from tkinter import filedialog, messagebox, ttk
from PIL import Image, ImageDraw
import blackops, crash_report, folders, pc2xb3, updater

ROOT = pc2xb3.ROOT
CLI = [str(ROOT/('pc2xb3-cli' + pc2xb3.EXE))] if pc2xb3.FROZEN else [sys.executable, '-u', str(ROOT/'pc2xb3.py')]
FOLDERS = (('pc', 'PC World at War', 'The folder with CoDWaW.exe, main and zone'),
           ('xbox', 'Xbox 360 World at War', 'The extracted game: default.xex, common.ff and so on'),
           ('codxe_patch', 'CodXe patch.ff', 'In the zone folder of the CodXe version that you play with, beside usermaps'),
           ('sdk', 'Xbox 360 SDK (optional)', "Needed for the map authors' own sounds"))



class Game:
    """What differs between the two converters: the tool behind it, its commands, its folders and where maps go."""
    def __init__(self, name, tool, command, folders, output, copy_to):
        self.name, self.tool, self.command, self.folders, self.output, self.copy_to = name, tool, command, folders, output, copy_to


GAMES = (Game('World at War', pc2xb3, [], FOLDERS, ROOT/'output', "CodXe's usermaps folder"),
         Game('Black Ops', blackops, ['bo1'], blackops.FOLDERS, blackops.OUTPUT, "the usermaps folder of CodXe's Black Ops folder"))
FILES = dict(codxe_patch=[('patch.ff', 'patch.ff')], key=[('Text files', '*.txt'), ('All files', '*.*')])     # the rest are folders


def icon(kind):
    """A green check mark, a yellow warning sign or a red X."""
    k = 8; im = Image.new('RGBA', (16*k, 16*k)); d = ImageDraw.Draw(im)
    def line(*xy, fill='white', width=2):
        d.line([v*k for v in xy], fill=fill, width=int(width*k), joint='curve')
        for x, y in (xy[:2], xy[-2:]): d.ellipse([(x-width/2)*k, (y-width/2)*k, (x+width/2)*k, (y+width/2)*k], fill=fill)
    if kind == 'WARNING':
        d.polygon([v*k for v in (8, 1, 15.5, 15, .5, 15)], fill='#f2b200'); line(8, 6, 8, 10, fill='#222222', width=1.8); line(8, 12.8, 8, 12.8, fill='#222222')
    else:
        d.ellipse([k//2, k//2, 15.5*k, 15.5*k], fill='#2e9e3f' if kind == 'OK' else '#d32f2f')
        if kind == 'OK': line(4.5, 8.3, 7, 10.8, 11.5, 5.6)
        else: line(5.2, 5.2, 10.8, 10.8); line(10.8, 5.2, 5.2, 10.8)
    out = io.BytesIO(); im.resize((16, 16), Image.LANCZOS).save(out, 'PNG')
    return tk.PhotoImage(data=base64.b64encode(out.getvalue()))


class Bars:
    """The Progress column of the map list: a bar for each map and, right of it, a red X when it cannot be converted.
    A ttk list cannot draw these, so each is a small canvas laid over its cell."""
    X = 22      # room for the X

    def __init__(self, list_, column, cross, blocked, hover):
        self.list, self.column, self.cross, self.blocked, self.hover = list_, column, cross, blocked, hover
        self.done = {}; self.failed = set(); self.cells = {}; self.waiting = False
        list_.config(yscrollcommand=lambda *_: self.later())
        for event in ('<Configure>', '<B1-Motion>', '<ButtonRelease-1>', '<<TreeviewSelect>>'): list_.bind(event, lambda _: self.later(), add='+')

    def set(self, item, percent, failed=False):
        self.done[item] = percent; self.failed.discard(item)
        if failed: self.failed.add(item)
        self.later()

    def remove(self, item):
        self.done.pop(item, None); self.failed.discard(item)
        if item in self.cells: self.cells.pop(item).destroy()

    def later(self):
        if not self.waiting: self.waiting = True; self.list.after_idle(self.draw)

    def cell(self, item):
        c = self.cells[item] = tk.Canvas(self.list, highlightthickness=0, bd=0)
        def click(e): self.list.event_generate('<Button-1>', x=c.winfo_x() + e.x, y=c.winfo_y() + e.y, state=e.state)
        c.bind('<Button-1>', click)
        for event, n in (('<MouseWheel>', None), ('<Button-4>', -1), ('<Button-5>', 1)):
            c.bind(event, lambda e, n=n: self.list.yview_scroll(n or (-1 if e.delta > 0 else 1), 'units'))
        c.bind('<Motion>', lambda e: self.hover(e, item if e.x >= c.winfo_width() - self.X else None)); c.bind('<Leave>', lambda _: self.hover())
        return c

    def draw(self):
        self.waiting = False
        for item, percent in self.done.items():
            box = self.list.bbox(item, self.column); c = self.cells.get(item)
            if not box:
                if c: c.place_forget()
                continue
            c = c or self.cell(item); x, y, w, h = box; c.place(x=x, y=y, width=w, height=h); c.delete('all')
            c.config(bg='#0078d7' if item in self.list.selection() else 'white')
            right = max(w - self.X - 2, 12); part = 4 + (right - 5) * percent / 100
            c.create_rectangle(4, 3, right, h - 4, fill='#e6e6e6', outline='#bcbcbc')
            if percent: c.create_rectangle(5, 4, part, h - 4, fill='#e57373' if item in self.failed else '#06b025', width=0)
            c.create_text((4 + right) / 2, h / 2, text=f'{percent}%', font=('Segoe UI', 8), fill='black')
            if self.blocked(item): c.create_image(right + self.X / 2 + 1, h / 2, image=self.cross)


class Menu(ttk.Frame):
    """The converter for one game. Both look the same: only the names and folders differ."""
    def __init__(self, app, game):
        super().__init__(app)
        self.app, self.game, self.tool, self.icons = app, game, game.tool, app.icons
        self.process = None; self.maps = {}; self.converted = set(); self.stopped = False
        self.needs = []; self.reasons = {}; self.why = []; self.records = {}; self.unsaved = self.queued = False
        self.output = []; self.problems = {}; self.sizes = {}; self.tip = self.tipped = None
        pad = dict(padx=12, pady=6)
        # Packed first, at the bottom: when the window is short the console shrinks, never the Convert bar.
        foot = ttk.Frame(self); foot.pack(side='bottom', fill='x', **pad)
        self.status = ttk.Label(foot, text=''); self.status.pack(side='left')
        self.go = ttk.Button(foot, text='Convert', command=self.run_convert); self.go.pack(side='right')
        self.save_log = ttk.Button(foot, text='Save Failure Log', command=self.save_failures, state='disabled'); self.save_log.pack(side='right', padx=6)
        self.busy = ttk.Progressbar(foot, mode='indeterminate', length=160)
        self.setup = ttk.LabelFrame(self, text=' Prerequisite Setup '); self.setup.pack(fill='x', **pad)
        self.paths = {}; self.marks = {}
        for row, (key, label, hint) in enumerate(self.game.folders):
            ttk.Label(self.setup, text=label).grid(row=row, column=0, sticky='w', padx=8, pady=3)
            self.paths[key] = tk.StringVar()
            entry = ttk.Entry(self.setup, textvariable=self.paths[key]); entry.grid(row=row, column=1, sticky='ew', pady=3)
            ttk.Button(self.setup, text='Browse', command=lambda k=key: self.browse(k)).grid(row=row, column=2, padx=8, pady=3)
            entry.bind('<FocusIn>', lambda _, h=hint: self.say(h))
            for event in ('<FocusOut>', '<Return>'): entry.bind(event, lambda _: self.look())
            self.marks[key] = mark = ttk.Label(self.setup); mark.grid(row=row, column=3, padx=(0, 8))
            mark.bind('<Enter>', lambda e, k=key, l=label: self.explain(e, k, l)); mark.bind('<Leave>', lambda _: self.show_tip())
        self.setup.columnconfigure(1, weight=1)
        foot = ttk.Frame(self.setup); foot.grid(row=len(self.game.folders), column=0, columnspan=4, sticky='ew', padx=8, pady=6)
        self.configured = tk.Label(foot, font=('Segoe UI', 9, 'bold')); self.configured.pack(side='left')
        self.prepare = ttk.Button(foot, text='Configure Tool', command=self.run_setup); self.prepare.pack(side='right')
        self.switch = ttk.Button(foot, text='Change Game', command=app.choose); self.switch.pack(side='right', padx=6)

        box = ttk.LabelFrame(self, text=' Maps '); box.pack(fill='both', expand=True, **pad)
        bar = ttk.Frame(box); bar.pack(fill='x', padx=8, pady=6)
        self.add = ttk.Button(bar, text='Add maps...', command=self.add_maps); self.add.pack(side='left')
        ttk.Button(bar, text='Remove', command=self.remove).pack(side='left', padx=6)
        ttk.Button(bar, text='Open Converted Folder', command=self.open_output).pack(side='right')
        self.list = ttk.Treeview(box, columns=('state', 'progress'), height=4, selectmode='extended')
        self.list.heading('#0', text='Map', anchor='w'); self.list.heading('state', text='Status', anchor='w'); self.list.heading('progress', text='Progress', anchor='w')
        self.list.column('#0', width=380); self.list.column('state', width=100, stretch=False); self.list.column('progress', width=240, minwidth=90)
        self.force = tk.BooleanVar()
        ttk.Checkbutton(box, text='Convert Incompatible Maps Anyways', variable=self.force, command=lambda: self.bars.later()).pack(side='bottom', anchor='w', padx=8, pady=6)
        self.list.pack(fill='both', expand=True, padx=8)
        self.bars = Bars(self.list, 'progress', self.icons['TOO LARGE'], self.blocked, self.hover_bar)
        self.list.bind('<Motion>', self.hover); self.list.bind('<Leave>', lambda _: self.hover())

        shell = ttk.LabelFrame(self, text=' Console '); shell.pack(fill='both', expand=True, **pad)
        self.log = tk.Text(shell, height=6, state='disabled', wrap='word', font=('Consolas', 9), relief='flat', bg='#0c0c0c', fg='#cccccc',
                           insertbackground='#cccccc', selectbackground='#264f78', padx=8, pady=6)
        bar = ttk.Scrollbar(shell, command=self.log.yview); self.log.config(yscrollcommand=bar.set)
        bar.pack(side='right', fill='y', pady=6, padx=(0, 8)); self.log.pack(fill='both', expand=True, padx=(8, 0), pady=6)
        for tag, colour in dict(name='#61afef', OK='#6ccb5f', WARNING='#e5c07b', MISSING='#f14c4c', DONE='#6ccb5f', STOPPED='#e5c07b', SKIPPED='#e5c07b', NEW='#6ccb5f', **{'TOO LARGE': '#f14c4c'}, FAILED='#f14c4c').items(): self.log.tag_config(tag, foreground=colour)

        self.load(); self.refresh()
        for line in app.greeting: self.print(*line)
        self.after(200, self.check)

    # ---- state
    def load(self):
        if self.tool.CONFIG.exists():
            for k, v in json.loads(self.tool.CONFIG.read_text('utf8')).items():
                if k in self.paths: self.paths[k].set(v)
        sdk = pc2xb3.find_sdk()
        if sdk: self.paths['sdk'].set(str(sdk))

    def refresh(self):
        ready, busy = self.tool.CONFIG.exists(), self.process is not None or self.app.updating
        self.switch.config(state='disabled' if busy else 'normal')
        self.prepare.config(state='disabled' if busy else 'normal')
        self.add.config(state='disabled' if busy else 'normal')
        self.save_log.config(state='normal' if self.unsaved and not busy and not self.queued else 'disabled')      # only when every map is done
        self.go.config(text='Stop' if busy else 'Convert', command=self.stop if busy else self.run_convert,
                       state='disabled' if self.app.updating else 'normal' if busy or ready and self.maps else 'disabled')
        if busy: self.busy.pack(side='right', padx=12); self.busy.start(12)
        else: self.busy.stop(); self.busy.pack_forget()
        if not busy: self.say('Choose your game folders, then press Configure Tool' if not ready else 'Add the mod folders of the maps you want to convert' if not self.maps else 'Ready')

    def say(self, text): self.status.config(text=text)

    def rate(self, item):
        """Show whether the map fits on a real console."""
        self.sizes[item] = self.tool.size_rating(self.maps[item]); self.list.item(item, image=self.icons[self.sizes[item][0]])

    def hover(self, event=None):
        """Explain the icon of the map under the cursor."""
        item = self.list.identify_row(event.y) if event and 'image' in self.list.identify_element(event.x, event.y) else None
        self.show_tip(event, item and self.sizes[item][2])

    def hover_bar(self, event=None, item=None):
        """Explain the red X beside a map's progress bar."""
        why = self.blocked(item) if item else []
        title = 'This map could not be converted:' if item in self.reasons else "This map can't be converted:"
        self.show_tip(event, why and '\n\u2022 '.join([title, *why]))

    def show_tip(self, event=None, text=None):
        if text != self.tipped or not text:
            if self.tip: self.tip.destroy(); self.tip = None
            self.tipped = text
            if not text: return
            self.tip = tk.Toplevel(self); self.tip.wm_overrideredirect(True); self.tip.attributes('-topmost', True)
            tk.Label(self.tip, text=text, justify='left', wraplength=460, bg='#ffffe1', fg='black', relief='solid', bd=1, padx=8, pady=5).pack()
            self.tip.update_idletasks()
        # On the other side of the cursor where it would leave the window's screen.
        w, h = self.tip.winfo_reqwidth(), self.tip.winfo_reqheight(); right, bottom = self.winfo_rootx() + self.winfo_width(), self.winfo_rooty() + self.winfo_height()
        x = event.x_root + 16 if event.x_root + 16 + w <= right else event.x_root - 8 - w
        y = event.y_root + 18 if event.y_root + 18 + h <= bottom else event.y_root - 8 - h
        self.tip.geometry(f'+{x}+{y}')

    def explain(self, event, key, label):
        """Say what a prerequisite is missing, and what to do about it."""
        need = self.need(label)
        if not need: return
        gone = self.tool.missing_files(key, Path(self.paths[key].get())) if need[1] == 'MISSING' and self.paths[key].get() else []
        text = f'{len(gone)} missing file{"s" * (len(gone) > 1)}:\n' + '\n'.join(f'\u2022 {name}  -  {where}' for name, where in gone) if gone else need[2] or 'found'
        self.show_tip(event, f'{need[0]}: {text}' + (f'\n\nWhat to do: {need[3]}' if need[3] else ''))

    def need(self, label):
        """The prerequisite that a folder's row stands for."""
        return next((n for n in self.needs if n[0] == label.removesuffix(' (optional)')), None)

    def blocked(self, item):
        """Why a map can't be converted: something setup lacks, its own files, its size, or how the last try ended."""
        if item in self.converted: return []
        out = [f'{name}: {detail}. {fix}' for name, state, detail, fix in self.needs if state == 'MISSING'] + self.problems[item]
        if self.sizes[item][0] == 'TOO LARGE' and not self.force.get() and not self.problems[item]:
            out.append(f'It is too large for the console.{self.sizes[item][2].partition(".")[2]}. Tick Convert Incompatible Maps Anyways to convert it for Xenia')
        return out + self.reasons.get(item, [])

    def print(self, text, state=None, detail=''):
        self.log.config(state='normal'); self.log.insert('end', '[PC2XB3]: ', 'name'); self.log.insert('end', text)
        if state: self.log.insert('end', state, state)
        if detail: self.log.insert('end', f' ({detail})')
        self.log.insert('end', '\n'); self.log.see('end'); self.log.config(state='disabled')

    def look(self):
        """Look for everything needed to convert maps, and mark each folder with what was found."""
        self.needs = list(self.tool.prerequisites({k: Path(v.get()) for k, v in self.paths.items() if v.get()}))
        for k, label, _ in self.game.folders:
            need = self.need(label); self.marks[k].config(image=self.icons[{'MISSING': 'TOO LARGE'}.get(need[1], need[1])] if need else '')
        missing = [n[0] for n in self.needs if n[1] == 'MISSING']
        text = 'Status: Configured' if not missing else 'Status: Not configured' if missing == ['Setup'] else 'Status: Not configured. Missing: ' + ', '.join(n for n in missing if n != 'Setup')
        self.configured.config(text=text, fg='#d32f2f' if missing else '#2e9e3f'); self.bars.later()
        return not missing

    def check(self):
        """Show in the console whether everything needed to convert maps is there, and how to get what is not."""
        self.print('Checking prerequisite status...'); ok = self.look()
        for name, state, detail, fix in self.needs:
            self.print(f'  {name}: ', state, detail)
            if fix: self.print(f'    What to do: {fix}')
        self.print('Done. Ready to convert.' if ok else f'Please configure PC2XB3 for {self.game.name} to get started.')

    # ---- buttons
    def browse(self, key):
        path = filedialog.askopenfilename(filetypes=FILES[key]) if key in FILES else filedialog.askdirectory()
        if not path: return
        self.paths[key].set(os.path.normpath(path))
        if key == 'xbox' and 'codxe_patch' in self.paths and not self.paths['codxe_patch'].get():
            found = pc2xb3.find_patch(Path(path))
            if found: self.paths['codxe_patch'].set(str(found))
        self.check()

    def add_maps(self):
        paths = folders.choose(self, 'Map folders, or folders with several of them')
        if not paths: return
        found = [f for p in paths for f in self.tool.maps_in(os.path.normpath(p))]
        if not found: messagebox.showinfo('PC2XB3', 'No map .ff file was found in those folders.\n\nInstall or unpack the PC map first, then choose its mod folder.'); return
        for f in found:
            if f not in self.maps.values():
                title = self.tool.arena_title(f.parent, f.stem)
                item = self.list.insert('', 'end', text=f.stem if title == f.stem else f'{title} ({f.stem})', values=('Standing By', ''))
                self.maps[item] = f; self.problems[item] = self.tool.map_problems(f); self.rate(item); self.bars.set(item, 0)
                self.print(f'{self.list.item(item, "text")}: ', self.sizes[item][0])
                for why in self.problems[item]: self.print('  ' + why)
        self.refresh()

    def remove(self):
        if self.process: return
        for i in self.list.selection(): self.list.delete(i); del self.maps[i], self.sizes[i], self.problems[i]; self.converted.discard(i); self.reasons.pop(i, None); self.records.pop(i, None); self.bars.remove(i)
        self.refresh()

    def open_output(self):
        out = self.game.output; out.mkdir(parents=True, exist_ok=True)
        os.startfile(out) if os.name == 'nt' else subprocess.Popen(['xdg-open', str(out)])

    def run_setup(self):
        self.look(); missing = [n for n in self.needs if n[1] == 'MISSING' and n[0] != 'Setup']
        if missing:
            self.check()
            messagebox.showwarning('PC2XB3', 'Setup cannot start yet. This is missing:\n\n' + '\n\n'.join(f'{name}: {detail}\nWhat to do: {fix}' for name, _, detail, fix in missing)); return
        args = ['setup']
        for k, _, _ in self.game.folders:
            if self.paths[k].get(): args += ['--' + k.replace('_', '-'), self.paths[k].get()]
        def finished(ok):
            self.say('Ready. Add the maps you want to convert' if ok else 'Setup did not finish. The reason is in the console')
            self.check() if ok else self.look()
        self.print('Starting setup'); self.start(args, finished)

    def run_convert(self):
        if not self.look():
            self.check(); self.say('Setup is not complete. The console shows what is missing'); return
        todo = [i for i in self.maps if i not in self.converted]; self.stopped = False
        for i in todo: self.reasons.pop(i, None); self.problems[i] = self.tool.map_problems(self.maps[i]); self.bars.set(i, 0)
        for i in [i for i in todo if self.problems[i]]:
            todo.remove(i); self.skip(i, self.problems[i])
        if not self.force.get():
            for i in [i for i in todo if self.sizes[i][0] == 'TOO LARGE']:
                todo.remove(i); self.skip(i, ['too large for the console'])
        if not todo: self.say('Nothing to convert. Point at the red X beside a map for the reason' if any(self.problems[i] for i in self.maps) else 'Nothing to convert. Tick Convert Incompatible Maps Anyways to convert maps with a red X' if any(s[0] == 'TOO LARGE' for s in self.sizes.values()) else 'All maps are done'); return
        def following(ok=None, done=None):
            if done:
                self.rate(done); state = 'Done' if ok else 'Stopped' if self.stopped else 'Failed'
                if ok: self.converted.add(done)
                if state == 'Failed': self.reasons[done] = self.why[:8] or ['It stopped without giving a reason. The console has its last messages']
                self.bars.set(done, 100 if ok else self.bars.done[done] if state == 'Failed' else 0, state == 'Failed')
                # The list only shows Standing By or Converting: how it went is in the console.
                self.list.set(done, 'state', 'Standing By'); self.print(f'{self.list.item(done, "text")}: ', state.upper())
                failed = state == 'Failed'; self.unsaved |= failed
                self.records[done] = self.list.item(done, 'text'), state, dict(console=self.output, reasons=self.reasons.get(done, ()), error=crash_report.last_error(self.began) if failed else '')
            if self.stopped or not todo:
                self.queued = False; self.refresh()
                if self.unsaved: self.print('Press Save Failure Log to keep the details of all maps in a file')
                if done:
                    good = sum(i in self.converted for i in self.maps)
                    self.say(f'{good} of {len(self.maps)} maps are done. Copy their folders into {self.game.copy_to}')
                return
            self.queued = True; item = todo.pop(0); self.list.set(item, 'state', 'Converting'); self.list.see(item)
            self.start(['convert', str(self.maps[item])] + (['--allow-too-large'] if self.force.get() else []), lambda good: following(good, item), item)
        following()

    def skip(self, item, why):
        self.print(f'{self.list.item(item, "text")}: ', 'SKIPPED', '. '.join(why)); self.records[item] = self.list.item(item, 'text'), 'Skipped', dict(reasons=why)

    def stop(self):
        self.stopped = True
        if not self.process: return
        if os.name == 'nt': subprocess.run(['taskkill', '/T', '/F', '/PID', str(self.process.pid)], capture_output=True, creationflags=0x08000000)
        else: self.process.terminate()

    # ---- running the tool
    def start(self, args, done, item=None):
        self.process = subprocess.Popen(CLI + self.game.command + args, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, encoding='utf8', errors='replace',
                                        env=dict(os.environ, PYTHONUTF8='1', PC2XB3_WINDOW='1'), creationflags=0x08000000 if os.name == 'nt' else 0)
        self.done, self.item, self.output, self.why, self.began = done, item, [], [], time.time() - 1; self.refresh(); self.say('Working. This takes a few minutes')
        def read(p):
            for line in p.stdout: self.app.lines.put((self, line))
            p.wait(); self.app.lines.put((self, p))
        threading.Thread(target=read, args=(self.process,), daemon=True).start()

    def received(self, line):
        """A line of the running tool's output, or the process itself once it has ended."""
        if isinstance(line, str) and line.startswith('@'):
            mark, _, value = line.strip().partition(' ')
            if mark == '@reason' and value not in self.why: self.why.append(value)
            elif mark == '@progress' and self.item: self.bars.set(self.item, max(self.bars.done[self.item], min(99, int(value))))
        elif isinstance(line, str):
            self.output.append(line)
            if line.strip() and not line.startswith('  size warning:'): self.print(line.rstrip())
        else:
            self.process = None; self.refresh(); self.done(line.returncode == 0)

    # ---- failure logs
    def save_failures(self):
        """One file about every map, once all of them are done."""
        try: path = crash_report.save(crash_report.build(self.records.values()))
        except OSError as e: self.print('The log could not be saved: ', 'FAILED', str(e)); return
        self.unsaved = False; self.records.pop('window', None); self.refresh(); self.print('Failure log saved: ', 'DONE', str(path))


class App(tk.Tk):
    def __init__(self):
        super().__init__()
        self.title('PC2XB3 ' + pc2xb3.VERSION)
        # Fit the screen: small laptop screens and display scaling above 100% left the Convert button off screen.
        width, height = min(820, self.winfo_screenwidth() - 40), min(720, self.winfo_screenheight() - 100)
        self.geometry(f'{width}x{height}+{max(0, (self.winfo_screenwidth() - width) // 2)}+{max(0, (self.winfo_screenheight() - height - 60) // 2)}')
        self.minsize(560, 420)
        self.lines = queue.Queue(); self.updating = False; self.menus = {}; self.menu = None
        self.report_callback_exception = self.program_error
        self.icons = {k: icon(k) for k in ('OK', 'WARNING', 'TOO LARGE')}
        number, _, beta = pc2xb3.VERSION.partition('-beta.')
        version = f'BETA V{number}.{beta}' if beta else f'V{number}'
        self.greeting = [('PC2XB3 ' + version,), ('by Lxcy',)]      # what a menu's console starts with
        self.start_page(version)
        self.protocol('WM_DELETE_WINDOW', self.close)
        self.after(100, self.poll); self.after(400, self.look_for_update)

    # ---- choosing the game
    def start_page(self, version):
        self.start = ttk.Frame(self); self.start.pack(fill='both', expand=True)
        box = ttk.Frame(self.start); box.place(relx=.5, rely=.45, anchor='center')
        ttk.Label(box, text='PC2XB3', font=('Segoe UI', 26, 'bold')).pack()
        ttk.Label(box, text=f'{version} by Lxcy').pack()
        ttk.Label(box, text='Which game are your maps from?', font=('Segoe UI', 12)).pack(pady=(28, 12))
        ttk.Style(self).configure('Game.TButton', font=('Segoe UI', 13, 'bold'), padding=(24, 22))
        row = ttk.Frame(box); row.pack()
        for game in GAMES: ttk.Button(row, text=game.name, style='Game.TButton', width=16, command=lambda g=game: self.open(g)).pack(side='left', padx=10)
        self.news = ttk.Label(self.start, text='', justify='center'); self.news.pack(side='bottom', pady=12)

    def open(self, game):
        """Show a game's menu. It is kept when the user goes back, with its maps and console."""
        self.start.pack_forget()
        if game.name not in self.menus: self.menus[game.name] = Menu(self, game)
        self.menu = self.menus[game.name]; self.menu.pack(fill='both', expand=True); self.menu.refresh()
        self.title(f'PC2XB3 {pc2xb3.VERSION} - {game.name}')

    def choose(self):
        """Back to the start page."""
        if self.menu: self.menu.pack_forget(); self.menu = None
        self.title('PC2XB3 ' + pc2xb3.VERSION); self.start.pack(fill='both', expand=True)

    def print(self, text, state=None, detail=''):
        """News that belongs to no game: on the start page and in the console of every menu, also ones opened later."""
        self.greeting.append((text, state, detail)); self.news.config(text=text + (state or '') + (f' ({detail})' if detail else ''))
        for menu in self.menus.values(): menu.print(text, state, detail)

    def refresh(self):
        for menu in self.menus.values(): menu.refresh()

    def close(self):
        busy = next((m for m in self.menus.values() if m.process), None)
        if busy and not messagebox.askokcancel('PC2XB3', 'Stop the conversion and close?'): return
        if busy: busy.stop()
        self.destroy()

    def poll(self):
        try:
            while True:
                source, value = self.lines.get_nowait()
                if isinstance(source, Menu): source.received(value)
                else: getattr(self, {'update': 'found_update', 'downloaded': 'downloaded', 'progress': 'progress'}[source])(value)
        except queue.Empty: pass
        self.after(100, self.poll)

    # ---- updates
    def look_for_update(self):
        self.print('Checking for updates...')
        def look():
            try: self.lines.put(('update', updater.newest(pc2xb3.VERSION)))
            except Exception as e: self.lines.put(('update', e))
        threading.Thread(target=look, daemon=True).start()

    def found_update(self, found):
        if isinstance(found, Exception): self.print('Could not check for updates', 'WARNING', str(found)[:120]); return
        if not found: self.print('PC2XB3 is up to date'); return
        version, url, sha256 = found
        self.print(f'PC2XB3 {version} is available')
        if not pc2xb3.FROZEN: self.print('This copy runs from source. Update it with git pull'); return
        self.update_dialog(version, url, sha256)

    def update_dialog(self, version, url, sha256):
        """A window in front of PC2XB3 that shows the update being installed. It starts by itself."""
        d = self.dialog = tk.Toplevel(self); d.title('PC2XB3 update'); d.transient(self); d.resizable(False, False)
        d.protocol('WM_DELETE_WINDOW', lambda: None)
        frame = ttk.Frame(d, padding=16); frame.pack(fill='both')
        ttk.Label(frame, text=f'Updating to PC2XB3 {version}', font=('Segoe UI', 11, 'bold')).pack(anchor='w')
        ttk.Label(frame, text=f'You have {pc2xb3.VERSION}. PC2XB3 restarts by itself when the update is done.\nYour settings and finished maps are kept.', justify='left').pack(anchor='w', pady=(6, 8))
        self.update_text = ttk.Label(frame, text='Starting the download...'); self.update_text.pack(anchor='w')
        self.update_bar = ttk.Progressbar(frame, length=400, maximum=1000); self.update_bar.pack(fill='x', pady=(6, 0))
        self.update_button = ttk.Button(frame, text='Continue without updating', command=d.destroy)
        d.update_idletasks()
        d.geometry(f'+{self.winfo_rootx() + (self.winfo_width() - d.winfo_width()) // 2}+{self.winfo_rooty() + (self.winfo_height() - d.winfo_height()) // 3}')
        d.grab_set()
        self.updating = True; self.refresh(); self.print(f'Downloading PC2XB3 {version}...')
        def fetch():
            try: self.lines.put(('downloaded', updater.download(url, sha256, ROOT, lambda done, total: self.lines.put(('progress', (done, total))))))
            except Exception as e: self.lines.put(('downloaded', e))
        threading.Thread(target=fetch, daemon=True).start()

    def progress(self, amount):
        done, total = amount
        if total: self.update_bar.config(value=1000 * done // total)
        self.update_text.config(text=f'Downloading... {done / 2**20:.0f} of {total / 2**20:.0f} MB' if total else f'Downloading... {done / 2**20:.0f} MB')

    def downloaded(self, app):
        if isinstance(app, Exception):
            self.updating = False; self.refresh(); self.print('The update failed', 'FAILED', str(app)[:160])
            self.update_text.config(text=f'The update failed: {str(app)[:160]}\nPC2XB3 tries again the next time it starts.', wraplength=400)
            self.dialog.protocol('WM_DELETE_WINDOW', self.dialog.destroy); self.update_button.pack(anchor='e', pady=(12, 0))
            return
        self.update_bar.config(value=1000); self.update_text.config(text='Installing and restarting...'); self.print('Installing the update and restarting...')
        self.after(600, lambda: (updater.install(app, ROOT, os.getpid(), restart=True), self.destroy()))

    # ---- failure logs
    def program_error(self, kind, value, trace):
        import traceback
        self.print('Something went wrong in PC2XB3: ', 'FAILED', f'{kind.__name__}: {value}'[:160])
        menu = self.menu or next(iter(self.menus.values()), None)
        if not menu: return
        menu.records['window'] = 'PC2XB3 window', 'Failed', dict(error=''.join(traceback.format_exception(kind, value, trace))); menu.unsaved = True
        menu.refresh()


if __name__ == '__main__':
    if os.name == 'nt':
        import ctypes; ctypes.windll.shcore.SetProcessDpiAwareness(1)
    App().mainloop()
