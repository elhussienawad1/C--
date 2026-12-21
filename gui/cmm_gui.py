#!/usr/bin/env python3
"""
C-- Compiler GUI (CMPN403 - Phase II, optional GUI)

A small Tkinter front end for ./compiler:
  * code editor with line numbers and syntax highlighting
  * open / save .cmm files, load any example from tests/
  * Compile (Ctrl+Enter / Cmd+Enter) runs the compiler and shows:
      - Errors & Warnings (click a message to jump to its line)
      - Quadruples
      - Symbol Table
      - Tokens
      - Raw Output

Run from the project root:
    make            # build ./compiler first
    python3 gui/cmm_gui.py [file.cmm]

Only the Python standard library is used.
"""
import os
import re
import subprocess
import sys
import tempfile
import tkinter as tk
from tkinter import filedialog, messagebox, ttk

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
COMPILER = os.path.join(ROOT, "compiler")

KEYWORDS = r"\b(if|else|while|repeat|until|for|switch|case|default|break|continue|return|" \
           r"class|public|private|print|const|true|false)\b"
TYPES = r"\b(int|float|char|bool|string|void)\b"

SAMPLE = """// Write C-- code here and press Compile (Ctrl+Enter)
class Counter {
private:
    int count;
    int step;
public:
    Counter(int s) { count = 0; step = s; }
    void tick() { count += step; }
    int value() { return count; }
};

int main() {
    Counter c(2);
    float total = 0;
    for (int i = 0; i < 5; i++) {
        c.tick();
        total += i * 1.5;
    }
    if (c.value() >= 10 && total > 0.0) {
        print("done");
    }
    return 0;
}
"""


class CompilerGUI:
    def __init__(self, root, path=None):
        self.root = root
        self.path = None
        self.root.title("C-- Compiler")
        self.root.geometry("1280x780")
        self.mono = ("Menlo", 13) if sys.platform == "darwin" else ("Consolas", 11)

        self._build_toolbar()
        self._build_body()
        self._build_statusbar()
        self._bind_keys()

        if path:
            self.open_file(path)
        else:
            self.set_code(SAMPLE)
        self.highlight()

    # ------------------------------------------------------------------ layout
    def _build_toolbar(self):
        bar = ttk.Frame(self.root, padding=(8, 6))
        bar.pack(side=tk.TOP, fill=tk.X)
        ttk.Button(bar, text="New", command=self.new_file).pack(side=tk.LEFT)
        ttk.Button(bar, text="Open…", command=self.open_dialog).pack(side=tk.LEFT, padx=4)
        ttk.Button(bar, text="Save", command=self.save).pack(side=tk.LEFT)
        ttk.Button(bar, text="Save As…", command=self.save_as).pack(side=tk.LEFT, padx=4)

        ttk.Label(bar, text="   Example:").pack(side=tk.LEFT)
        self.examples = self._find_examples()
        self.example_var = tk.StringVar()
        box = ttk.Combobox(bar, textvariable=self.example_var, width=34, state="readonly",
                           values=list(self.examples.keys()))
        box.pack(side=tk.LEFT, padx=4)
        box.bind("<<ComboboxSelected>>",
                 lambda e: self.open_file(self.examples[self.example_var.get()]))

        self.tokens_var = tk.BooleanVar(value=True)
        ttk.Checkbutton(bar, text="Show tokens", variable=self.tokens_var).pack(side=tk.LEFT, padx=8)

        ttk.Button(bar, text="▶  Compile", command=self.compile).pack(side=tk.RIGHT)
        ttk.Button(bar, text="Build compiler (make)", command=self.build).pack(side=tk.RIGHT, padx=6)

    def _build_body(self):
        paned = ttk.PanedWindow(self.root, orient=tk.HORIZONTAL)
        paned.pack(fill=tk.BOTH, expand=True, padx=8, pady=(0, 4))

        # --- editor with line numbers
        left = ttk.Frame(paned)
        self.lines = tk.Text(left, width=4, padx=4, takefocus=0, border=0, state=tk.DISABLED,
                             background="#f0f0f0", foreground="#888", font=self.mono)
        self.lines.pack(side=tk.LEFT, fill=tk.Y)
        self.editor = tk.Text(left, wrap=tk.NONE, undo=True, font=self.mono, tabs=("1c",),
                              background="#ffffff", foreground="#1a1a1a", insertbackground="#000")
        ysb = ttk.Scrollbar(left, orient=tk.VERTICAL, command=self._scroll_both)
        xsb = ttk.Scrollbar(left, orient=tk.HORIZONTAL, command=self.editor.xview)
        self.editor.configure(yscrollcommand=lambda a, b: (ysb.set(a, b), self.lines.yview_moveto(a)),
                              xscrollcommand=xsb.set)
        ysb.pack(side=tk.RIGHT, fill=tk.Y)
        xsb.pack(side=tk.BOTTOM, fill=tk.X)
        self.editor.pack(side=tk.LEFT, fill=tk.BOTH, expand=True)
        for tag, color in (("kw", "#7a3dd8"), ("type", "#0a7a72"), ("str", "#b0510a"),
                           ("num", "#b0510a"), ("com", "#7d8796")):
            self.editor.tag_configure(tag, foreground=color)
        self.editor.tag_configure("errline", background="#fde8e8")
        self.editor.tag_configure("warnline", background="#fff6d6")
        self.editor.tag_configure("jump", background="#d6e4ff")
        paned.add(left, weight=1)

        # --- results
        self.tabs = ttk.Notebook(paned)
        paned.add(self.tabs, weight=1)

        f = ttk.Frame(self.tabs)
        self.diag = tk.Listbox(f, font=self.mono, activestyle="none")
        self.diag.pack(fill=tk.BOTH, expand=True)
        self.diag.bind("<<ListboxSelect>>", self._jump_to_diag)
        self.tabs.add(f, text="Errors & Warnings")

        self.quads = self._table(["#", "OP", "ARG1", "ARG2", "RESULT"], [50, 100, 150, 150, 150])
        self.tabs.add(self.quads.master, text="Quadruples")

        self.symbols = self._table(
            ["#", "NAME", "KIND", "TYPE", "SCOPE", "LEVEL", "LINE", "INIT", "USED", "DETAILS"],
            [40, 100, 90, 70, 140, 45, 45, 45, 45, 300])
        self.symbols.bind("<Double-1>", self._jump_to_symbol)
        self.tabs.add(self.symbols.master, text="Symbol Table")

        self.tokens = self._table(["LINE", "TOKEN", "LEXEME"], [60, 160, 300])
        self.tabs.add(self.tokens.master, text="Tokens")

        f = ttk.Frame(self.tabs)
        self.raw = tk.Text(f, font=self.mono, wrap=tk.NONE)
        self.raw.pack(fill=tk.BOTH, expand=True)
        self.tabs.add(f, text="Raw Output")

    def _table(self, cols, widths):
        frame = ttk.Frame(self.tabs)
        tree = ttk.Treeview(frame, columns=cols, show="headings")
        for c, w in zip(cols, widths):
            tree.heading(c, text=c)
            tree.column(c, width=w, anchor=tk.W, stretch=(c == cols[-1]))
        sb = ttk.Scrollbar(frame, orient=tk.VERTICAL, command=tree.yview)
        tree.configure(yscrollcommand=sb.set)
        sb.pack(side=tk.RIGHT, fill=tk.Y)
        tree.pack(fill=tk.BOTH, expand=True)
        tree.tag_configure("label", background="#eef2f7")
        tree.tag_configure("func", background="#e5ecfa")
        return tree

    def _build_statusbar(self):
        self.status = tk.StringVar(value="Ready")
        self.status_label = tk.Label(self.root, textvariable=self.status, anchor=tk.W,
                                     padx=10, pady=4, background="#e9edf2")
        self.status_label.pack(side=tk.BOTTOM, fill=tk.X)

    def _bind_keys(self):
        for seq in ("<Control-Return>", "<Command-Return>"):
            self.root.bind(seq, lambda e: (self.compile(), "break")[1])
        for seq in ("<Control-s>", "<Command-s>"):
            self.root.bind(seq, lambda e: self.save())
        for seq in ("<Control-o>", "<Command-o>"):
            self.root.bind(seq, lambda e: self.open_dialog())
        self.editor.bind("<KeyRelease>", lambda e: self.highlight())

    def _scroll_both(self, *args):
        self.editor.yview(*args)
        self.lines.yview(*args)

    # ------------------------------------------------------------------ files
    def _find_examples(self):
        out = {}
        tests = os.path.join(ROOT, "tests")
        if os.path.isdir(tests):
            for sub in sorted(os.listdir(tests)):
                d = os.path.join(tests, sub)
                if os.path.isdir(d):
                    for name in sorted(os.listdir(d)):
                        if name.endswith(".cmm"):
                            out[f"{sub}/{name}"] = os.path.join(d, name)
        return out

    def set_code(self, text):
        self.editor.delete("1.0", tk.END)
        self.editor.insert("1.0", text)
        self.editor.edit_reset()
        self.highlight()

    def new_file(self):
        self.path = None
        self.set_code("")
        self.root.title("C-- Compiler — untitled")

    def open_dialog(self):
        p = filedialog.askopenfilename(initialdir=os.path.join(ROOT, "tests"),
                                       filetypes=[("C-- source", "*.cmm"), ("All files", "*")])
        if p:
            self.open_file(p)

    def open_file(self, p):
        try:
            with open(p, encoding="utf-8") as f:
                self.set_code(f.read())
        except OSError as e:
            messagebox.showerror("Open failed", str(e))
            return
        self.path = p
        self.root.title(f"C-- Compiler — {os.path.relpath(p, ROOT)}")
        self.status.set(f"Opened {p}")

    def save(self):
        if not self.path:
            return self.save_as()
        with open(self.path, "w", encoding="utf-8") as f:
            f.write(self.code())
        self.status.set(f"Saved {self.path}")

    def save_as(self):
        p = filedialog.asksaveasfilename(defaultextension=".cmm",
                                         filetypes=[("C-- source", "*.cmm")])
        if p:
            self.path = p
            self.save()
            self.root.title(f"C-- Compiler — {os.path.basename(p)}")

    def code(self):
        return self.editor.get("1.0", "end-1c")

    # ------------------------------------------------------------------ editor
    def highlight(self):
        ed = self.editor
        for tag in ("kw", "type", "str", "num", "com"):
            ed.tag_remove(tag, "1.0", tk.END)
        text = self.code()
        rules = [("num", r"\b\d+(\.\d+)?\b"), ("type", TYPES), ("kw", KEYWORDS),
                 ("str", r"\"([^\"\\\n]|\\.)*\"?|'([^'\\\n]|\\.)*'?"),
                 ("com", r"//[^\n]*|/\*.*?(\*/|$)")]
        for tag, pattern in rules:
            for m in re.finditer(pattern, text, re.S):
                ed.tag_add(tag, f"1.0+{m.start()}c", f"1.0+{m.end()}c")
        ed.tag_raise("com")
        self._update_line_numbers()

    def _update_line_numbers(self):
        n = int(self.editor.index("end-1c").split(".")[0])
        self.lines.configure(state=tk.NORMAL)
        self.lines.delete("1.0", tk.END)
        self.lines.insert("1.0", "\n".join(str(i) for i in range(1, n + 1)))
        self.lines.configure(state=tk.DISABLED)
        self.lines.yview_moveto(self.editor.yview()[0])

    def goto_line(self, line):
        self.editor.tag_remove("jump", "1.0", tk.END)
        self.editor.tag_add("jump", f"{line}.0", f"{line}.end+1c")
        self.editor.see(f"{line}.0")
        self.editor.mark_set(tk.INSERT, f"{line}.0")
        self.editor.focus_set()

    def _jump_to_diag(self, _):
        sel = self.diag.curselection()
        if sel:
            m = re.search(r"line (\d+)", self.diag.get(sel[0]))
            if m:
                self.goto_line(int(m.group(1)))

    def _jump_to_symbol(self, _):
        item = self.symbols.focus()
        if item:
            self.goto_line(int(self.symbols.item(item, "values")[6]))

    # ------------------------------------------------------------------ compile
    def build(self):
        try:
            r = subprocess.run(["make"], cwd=ROOT, capture_output=True, text=True)
        except FileNotFoundError:
            messagebox.showerror("Build failed", "'make' was not found.")
            return
        self.raw.delete("1.0", tk.END)
        self.raw.insert("1.0", r.stdout + r.stderr)
        self.tabs.select(4)
        self._set_status("Compiler built" if r.returncode == 0 else "Build failed", r.returncode == 0)

    def _set_status(self, text, ok):
        self.status.set(text)
        self.status_label.configure(background="#dff3e6" if ok else "#fde8e8")

    def compile(self):
        if not os.path.exists(COMPILER):
            if messagebox.askyesno("Compiler not built", "./compiler was not found. Run make now?"):
                self.build()
            if not os.path.exists(COMPILER):
                return
        with tempfile.TemporaryDirectory() as tmp:
            src = os.path.join(tmp, "input.cmm")
            with open(src, "w", encoding="utf-8") as f:
                f.write(self.code())
            cmd = [COMPILER, "-o", tmp] + (["-t"] if self.tokens_var.get() else []) + [src]
            r = subprocess.run(cmd, capture_output=True, text=True)
            quads = self._read_tsv(os.path.join(tmp, "quads.tsv"))
            symbols = self._read_tsv(os.path.join(tmp, "symbols.tsv"))
        self._show(r, quads, symbols)

    @staticmethod
    def _read_tsv(path):
        if not os.path.exists(path):
            return []
        with open(path, encoding="utf-8") as f:
            return [line.rstrip("\n").split("\t") for line in f if line.strip()]

    def _show(self, r, quads, symbols):
        out, err = r.stdout, r.stderr
        self.raw.delete("1.0", tk.END)
        self.raw.insert("1.0", err + "\n" + out)

        # errors and warnings, highlighted in the editor
        self.diag.delete(0, tk.END)
        self.editor.tag_remove("errline", "1.0", tk.END)
        self.editor.tag_remove("warnline", "1.0", tk.END)
        self.editor.tag_remove("jump", "1.0", tk.END)
        n_err = n_warn = 0
        seen = set()   # the -t token dump runs the lexer twice, so lexical errors repeat
        for line in err.splitlines():
            if not re.search(r"(error|warning) at line \d+", line) or line in seen:
                continue
            seen.add(line)
            is_err = "error" in line.split(" at line")[0]
            self.diag.insert(tk.END, ("✖  " if is_err else "⚠  ") + line)
            self.diag.itemconfigure(tk.END, foreground="#b42318" if is_err else "#8a6100")
            ln = int(re.search(r"line (\d+)", line).group(1))
            self.editor.tag_add("errline" if is_err else "warnline", f"{ln}.0", f"{ln}.end+1c")
            n_err += is_err
            n_warn += not is_err
        if n_err == 0 and n_warn == 0:
            self.diag.insert(tk.END, "✔  No errors or warnings")
            self.diag.itemconfigure(tk.END, foreground="#18794e")

        # quadruples
        self.quads.delete(*self.quads.get_children())
        for i, q in enumerate(quads, 1):
            q = (q + ["", "", "", ""])[:4]
            tag = "label" if q[0] == "LABEL" else "func" if q[0] in ("FUNC", "ENDFUNC", "CLASS", "ENDCLASS") else ""
            self.quads.insert("", tk.END, values=[i] + [x or "-" for x in q], tags=(tag,))

        # symbol table
        self.symbols.delete(*self.symbols.get_children())
        for s in symbols:
            self.symbols.insert("", tk.END, values=s)

        # tokens (printed by -t on stdout between the TOKENS banner and a blank line)
        self.tokens.delete(*self.tokens.get_children())
        in_tokens = False
        for line in out.splitlines():
            if "TOKENS" in line and line.startswith("="):
                in_tokens = True
                continue
            if in_tokens:
                if not line.strip():
                    break
                parts = line.split(None, 2)
                if parts and parts[0] != "LINE":
                    self.tokens.insert("", tk.END, values=(parts + ["", ""])[:3])

        ok = r.returncode == 0
        if ok:
            self._set_status(f"Compilation successful — {len(quads)} quadruples, "
                             f"{len(symbols)} symbols, {n_warn} warning(s)", True)
            self.tabs.select(1 if n_warn == 0 else 0)
        else:
            self._set_status(f"Compilation failed — {n_err} error(s), {n_warn} warning(s)", False)
            self.tabs.select(0)


def main():
    root = tk.Tk()
    try:
        ttk.Style().theme_use("clam" if sys.platform != "darwin" else "aqua")
    except tk.TclError:
        pass
    CompilerGUI(root, sys.argv[1] if len(sys.argv) > 1 else None)
    root.mainloop()


if __name__ == "__main__":
    main()
