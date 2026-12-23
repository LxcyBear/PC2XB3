#!/usr/bin/env python3
"""The PC2XB3 window. It runs the command line tool, so both do exactly the same."""
import base64, io, json, os, queue, subprocess, sys, threading, tkinter as tk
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
    def __init__(self, name, tool, command, folders, required, output, copy_to):
        self.name, self.tool, self.command, self.folders, self.required, self.output, self.copy_to = name, tool, command, folders, required, output, copy_to


GAMES = (Game('World at War', pc2xb3, [], FOLDERS, ('pc', 'xbox'), ROOT/'output', "CodXe's usermaps folder"),
         Game('Black Ops', blackops, ['bo1'], blackops.FOLDERS, ('pc', 'xbox', 'key'), blackops.OUTPUT, "the usermaps folder of CodXe's Black Ops folder"))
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


class Menu(ttk.Frame):
    """The converter for one game."""
    def __init__(self, app, game):
        super().__init__(app)
        self.app, self.game, self.tool = app, game, game.tool
        self.process = None; self.maps = {}; self.converted = set(); self.stopped = False; self.output = []
        self.sizes = {}; self.tip = self.tipped = None; self.icons = app.icons
        pad = dict(padx=12, pady=6)
        top = ttk.Frame(self); top.pack(fill='x', padx=12, pady=(8, 0))
        ttk.Label(top, text=game.name, font=('Segoe UI', 13, 'bold')).pack(side='left')
        self.switch = ttk.Button(top, text='Change Game', command=app.choose); self.switch.pack(side='right')
        # Packed first, at the bottom: when the window is short the console shrinks, never the Convert bar.
        foot = ttk.Frame(self); foot.pack(side='bottom', fill='x', **pad)
        self.status = ttk.Label(foot, text=''); self.status.pack(side='left')
        self.go = ttk.Button(foot, text='Convert', command=self.run_convert); self.go.pack(side='right')
        self.busy = ttk.Progressbar(foot, mode='indeterminate', length=160)
        self.setup = ttk.LabelFrame(self, text=' Prerequisite Setup '); self.setup.pack(fill='x', **pad)
        self.paths = {}
        for row, (key, label, hint) in enumerate(game.folders):
            ttk.Label(self.setup, text=label).grid(row=row, column=0, sticky='w', padx=8, pady=3)
            self.paths[key] = tk.StringVar()
            entry = ttk.Entry(self.setup, textvariable=self.paths[key]); entry.grid(row=row, column=1, sticky='ew', pady=3)
            ttk.Button(self.setup, text='Browse', command=lambda k=key: self.browse(k)).grid(row=row, column=2, padx=8, pady=3)
            entry.bind('<FocusIn>', lambda _, h=hint: self.say(h))
        self.setup.columnconfigure(1, weight=1)
        foot = ttk.Frame(self.setup); foot.grid(row=len(game.folders), column=0, columnspan=3, sticky='ew', padx=8, pady=6)
        self.configured = tk.Label(foot, font=('Segoe UI', 9, 'bold')); self.configured.pack(side='left')
        self.prepare = ttk.Button(foot, text='Configure Tool', command=self.run_setup); self.prepare.pack(side='right')

        box = ttk.LabelFrame(self, text=' Maps '); box.pack(fill='both', expand=True, **pad)
        bar = ttk.Frame(box); bar.pack(fill='x', padx=8, pady=6)
        self.add = ttk.Button(bar, text='Add maps...', command=self.add_maps); self.add.pack(side='left')
        ttk.Button(bar, text='Remove', command=self.remove).pack(side='left', padx=6)
        ttk.Button(bar, text='Open Converted Folder', command=self.open_output).pack(side='right')
        self.list = ttk.Treeview(box, columns=('type', 'state'), height=4, selectmode='extended')
        self.list.heading('#0', text='Map', anchor='w'); self.list.heading('type', text='Type', anchor='w'); self.list.heading('state', text='Status', anchor='w')
        self.list.column('#0', width=380); self.list.column('type', width=70, stretch=False); self.list.column('state', width=170)
        self.force = tk.BooleanVar()
        ttk.Checkbutton(box, text='Convert Incompatible Maps Anyways', variable=self.force).pack(side='bottom', anchor='w', padx=8, pady=6)
        self.list.pack(fill='both', expand=True, padx=8)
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
        sdk = 'sdk' in self.paths and pc2xb3.find_sdk()
        if sdk: self.paths['sdk'].set(str(sdk))

    def refresh(self):
        ready, busy = self.tool.CONFIG.exists(), self.process is not None or self.app.updating
        self.switch.config(state='disabled' if busy else 'normal')
        self.prepare.config(state='disabled' if busy else 'normal')
        self.add.config(state='disabled' if busy else 'normal')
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
        if item != self.tipped or not item:
            if self.tip: self.tip.destroy(); self.tip = None
            self.tipped = item
            if not item: return
            self.tip = tk.Toplevel(self); self.tip.wm_overrideredirect(True); self.tip.attributes('-topmost', True)
            tk.Label(self.tip, text=self.sizes[item][2], justify='left', wraplength=380, bg='#ffffe1', fg='black', relief='solid', bd=1, padx=8, pady=5).pack()
        if self.tip: self.tip.geometry(f'+{event.x_root+16}+{event.y_root+18}')

    def print(self, text, state=None, detail=''):
        self.log.config(state='normal'); self.log.insert('end', '[PC2XB3]: ', 'name'); self.log.insert('end', text)
        if state: self.log.insert('end', state, state)
        if detail: self.log.insert('end', f' ({detail})')
        self.log.insert('end', '\n'); self.log.see('end'); self.log.config(state='disabled')

    def check(self):
        """Show in the console whether everything needed to convert maps is there."""
        self.print('Checking prerequisite status...')
        missing = []
        for name, state, detail in self.tool.prerequisites({k: Path(v.get()) for k, v in self.paths.items() if v.get()}):
            self.print(f'  {name}: ', state, '' if state == 'MISSING' else detail)
            if state == 'MISSING': missing.append(name)
        ok = not missing
        self.configured.config(text='Status: Configured' if ok else 'Status: Not configured', fg='#2e9e3f' if ok else '#d32f2f')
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
                item = self.list.insert('', 'end', text=f.stem if title == f.stem else f'{title} ({f.stem})', values=(self.tool.map_type(f), 'Standing By'))
                self.maps[item] = f; self.rate(item)
                self.print(f'{self.list.item(item, "text")} [{self.tool.map_type(f)}]: ', self.sizes[item][0])
        self.refresh()

    def remove(self):
        if self.process: return
        for i in self.list.selection(): self.list.delete(i); del self.maps[i], self.sizes[i]; self.converted.discard(i)
        self.refresh()

    def open_output(self):
        out = self.game.output; out.mkdir(parents=True, exist_ok=True)
        os.startfile(out) if os.name == 'nt' else subprocess.Popen(['xdg-open', str(out)])

    def run_setup(self):
        missing = [label for k, label, _ in self.game.folders if k in self.game.required and not self.paths[k].get()]
        if missing: messagebox.showinfo('PC2XB3', 'Choose these first: ' + ', '.join(missing)); return
        args = ['setup']
        for k, _, _ in self.game.folders:
            if self.paths[k].get(): args += ['--' + k.replace('_', '-'), self.paths[k].get()]
        def finished(ok):
            self.say('Ready. Add the maps you want to convert' if ok else 'Setup did not finish. The reason is in the console')
            if ok: self.check()
        self.print('Starting setup'); self.start(args, finished)

    def run_convert(self):
        todo = [i for i in self.maps if i not in self.converted]; self.stopped = False
        if not self.force.get():
            for i in [i for i in todo if self.sizes[i][0] == 'TOO LARGE']:
                todo.remove(i); self.print(f'{self.list.item(i, "text")}: ', 'SKIPPED', 'too large for the console')
        if not todo: self.say('Nothing to convert. Tick Convert Incompatible Maps Anyways to convert maps with a red X' if any(s[0] == 'TOO LARGE' for s in self.sizes.values()) else 'All maps are done'); return
        def following(ok=None, done=None):
            if done:
                self.rate(done); state = 'Done' if ok else 'Stopped' if self.stopped else 'Failed'
                if ok: self.converted.add(done)
                # The list only shows Standing By or Converting: how it went is in the console.
                self.list.set(done, 'state', 'Standing By'); self.print(f'{self.list.item(done, "text")}: ', state.upper())
                if state == 'Failed': self.app.offer_report('conversion', f'{self.list.item(done, "text")} [{self.game.name}]', list(self.output))
            if self.stopped or not todo:
                if done:
                    good = sum(i in self.converted for i in self.maps)
                    self.say(f'{good} of {len(self.maps)} maps are done. Copy their folders into {self.game.copy_to}')
                return
            item = todo.pop(0); self.list.set(item, 'state', 'Converting'); self.list.see(item)
            self.start(['convert', str(self.maps[item])] + (['--allow-too-large'] if self.force.get() else []), lambda good: following(good, item), item)
        following()

    def stop(self):
        self.stopped = True
        if not self.process: return
        if os.name == 'nt': subprocess.run(['taskkill', '/T', '/F', '/PID', str(self.process.pid)], capture_output=True, creationflags=0x08000000)
        else: self.process.terminate()

    # ---- running the tool
    def start(self, args, done, item=None):
        self.process = subprocess.Popen(CLI + self.game.command + args, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, encoding='utf8', errors='replace',
                                        env=dict(os.environ, PYTHONUTF8='1'), creationflags=0x08000000 if os.name == 'nt' else 0)
        self.done, self.item, self.output = done, item, []; self.refresh(); self.say('Working. This takes a few minutes')
        def read(p):
            for line in p.stdout: self.app.lines.put((self, line))
            p.wait(); self.app.lines.put((self, p))
        threading.Thread(target=read, args=(self.process,), daemon=True).start()

    def received(self, line):
        """A line of the running tool's output, or the process itself once it has ended."""
        if isinstance(line, str):
            self.output.append(line)
            if line.strip() and not line.startswith('  size warning:'): self.print(line.rstrip())
        else:
            self.process = None; self.refresh(); self.done(line.returncode == 0)


class App(tk.Tk):
    def __init__(self):
        super().__init__()
        self.title('PC2XB3 ' + pc2xb3.VERSION)
        # Fit the screen: small laptop screens and display scaling above 100% left the Convert button off screen.
        width, height = min(820, self.winfo_screenwidth() - 40), min(750, self.winfo_screenheight() - 100)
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
                else: getattr(self, {'update': 'found_update', 'downloaded': 'downloaded', 'progress': 'progress', 'reported': 'reported'}[source])(value)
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

    # ---- crash reports
    def program_error(self, kind, value, trace):
        import traceback
        text = ''.join(traceback.format_exception(kind, value, trace))
        self.print('Something went wrong in PC2XB3: ', 'FAILED', f'{kind.__name__}: {value}'[:160])
        self.offer_report('program', 'PC2XB3 window', [], text)

    def offer_report(self, kind, what, console, error=None):
        """Ask before sending anything. The user sees exactly what would be sent."""
        if not crash_report.asking(): return
        title, body = crash_report.build(kind, what, console, error)
        sig = crash_report.signature(body)
        if crash_report.seen(sig): return
        win = tk.Toplevel(self); win.title('PC2XB3: share this crash report?'); win.transient(self); win.geometry('640x480')
        ttk.Label(win, text=f'{what} did not work. You can send this report to the PC2XB3 project on GitHub so it can be fixed.\n'
                            'Your Windows user name, folder paths and email addresses have been removed. This is everything that would be sent:',
                  wraplength=600, justify='left').pack(fill='x', padx=12, pady=(12, 6))
        text = tk.Text(win, wrap='word', font=('Consolas', 9), height=16); text.insert('1.0', title + '\n\n' + body); text.config(state='disabled')
        text.pack(fill='both', expand=True, padx=12)
        never = tk.BooleanVar()
        bar = ttk.Frame(win); bar.pack(fill='x', padx=12, pady=10)
        ttk.Checkbutton(bar, text="Don't ask again", variable=never).pack(side='left')
        def close(share):
            if never.get(): crash_report.stop_asking()
            crash_report.remember(sig); win.destroy()
            if not share: return
            self.print('Sending the crash report...')
            def work():
                try: self.lines.put(('reported', crash_report.send(title, body, clip=lambda t: self.after(0, lambda: (self.clipboard_clear(), self.clipboard_append(t))))))
                except Exception as e: self.lines.put(('reported', ('failed', str(e))))
            threading.Thread(target=work, daemon=True).start()
        ttk.Button(bar, text='Share on GitHub', command=lambda: close(True)).pack(side='right')
        ttk.Button(bar, text="Don't share", command=lambda: close(False)).pack(side='right', padx=6)
        win.protocol('WM_DELETE_WINDOW', lambda: close(False))

    def reported(self, result):
        how, detail = result
        if how == 'posted': self.print('Crash report posted: ', 'DONE', detail)
        elif how == 'browser': self.print('Crash report opened in your browser. ', 'NEW', detail)
        else: self.print('The crash report could not be sent: ', 'FAILED', detail[:160])


if __name__ == '__main__':
    if os.name == 'nt':
        import ctypes; ctypes.windll.shcore.SetProcessDpiAwareness(1)
    App().mainloop()
