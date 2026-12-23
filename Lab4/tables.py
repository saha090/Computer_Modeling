"""Read the nine original TetGen tables for each spectral class."""
import sqlite3
import tkinter as tk
from tkinter import ttk
from pathlib import Path
import ctypes

ctypes.windll.user32.SetProcessDPIAware()
root = tk.Tk()
root.title('StarCube   /   Таблицы SQLite')
scale = root.winfo_fpixels('1i')/96
root.geometry(f'{int(880*scale)}x{int(520*scale)}')
ttk.Style().configure('Treeview', rowheight=int(26*scale))
bar = ttk.Frame(root, padding=12)
bar.pack(fill='x')
tables = ['node','edge','face','ele','neigh','v_node','v_edge','v_face','v_cell']
page = 0


def load(step=0):
    global page
    page = page+step if step else 0
    table = source.get()
    suffix = 'VD' if table.startswith('v_') else 'DT'
    path = Path(__file__).parent/'data'/f'{star.get()}_{suffix}.sqlite'
    db = sqlite3.connect(path.resolve().as_uri()+'?mode=ro', uri=True)
    total = db.execute(f'SELECT COUNT(*) FROM {table}').fetchone()[0]
    rows = db.execute(f'SELECT * FROM {table} WHERE id>? ORDER BY id LIMIT 100',(page*100,))
    grid.delete(*grid.get_children())
    names = [c[0] for c in rows.description]
    grid['columns'] = names
    for name in names:
        grid.heading(name,text=name)
        grid.column(name,width=int(scale*(550 if name=='links' else 112)))
    for row in rows:
        grid.insert('', 'end',values=['' if v is None else v for v in row])
    db.close()
    info['text'] = f'{page*100+1}–{min(total,(page+1)*100)} из {total}'
    prev['state'] = 'normal' if page else 'disabled'
    nxt['state'] = 'normal' if (page+1)*100<total else 'disabled'
    grid.yview_moveto(0)


def choice(items):
    box = ttk.Combobox(bar,values=items,state='readonly',width=10)
    box.current(0)
    box.pack(side='left',padx=6)
    box.bind('<<ComboboxSelected>>',lambda event: load())
    return box


star = choice(list('OBAFGKM'))
source = choice(tables)
prev = ttk.Button(bar,text='Назад',command=lambda:load(-1))
nxt = ttk.Button(bar,text='Далее',command=lambda:load(1))
info = ttk.Label(bar)
for widget in (prev,nxt,info):
    widget.pack(side='left',padx=6)
grid = ttk.Treeview(root,show='headings')
for side,axis in [('bottom','x'),('right','y')]:
    scroll = ttk.Scrollbar(root,orient='horizontal' if axis=='x' else 'vertical',
                           command=getattr(grid,axis+'view'))
    grid[axis+'scrollcommand'] = scroll.set
    scroll.pack(side=side,fill=axis)
grid.pack(fill='both',expand=True)
load()
root.mainloop()
