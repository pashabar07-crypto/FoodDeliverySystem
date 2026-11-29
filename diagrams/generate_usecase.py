from pathlib import Path
import math
from PIL import Image, ImageDraw, ImageFont

OUT = Path(r"D:\University\2 курс\КУРСОВАЯ\КП_Барановский\diagrams\uml_use_case_diagram.png")
W, H = 5200, 3600
img = Image.new("RGB", (W, H), "white")
draw = ImageDraw.Draw(img)

FONT = ImageFont.truetype(r"C:\Windows\Fonts\times.ttf", 48)
BOLD = ImageFont.truetype(r"C:\Windows\Fonts\timesbd.ttf", 54)
SMALL = ImageFont.truetype(r"C:\Windows\Fonts\timesbd.ttf", 42)

def text_size(text, font):
    box = draw.textbbox((0, 0), text, font=font)
    return box[2] - box[0], box[3] - box[1]

def centered_text(x, y, text, font):
    lines = text.split("\n")
    sizes = [text_size(line, font) for line in lines]
    total = sum(h for _, h in sizes) + 16 * (len(lines) - 1)
    current = y - total / 2
    for line, (w, h) in zip(lines, sizes):
        draw.text((x - w / 2, current), line, fill="black", font=font)
        current += h + 16

def actor(x, y, label):
    r = 48
    draw.ellipse((x - r, y - r, x + r, y + r), fill="white", outline="black", width=7)
    draw.line((x, y + r, x, y + 180), fill="black", width=7)
    draw.line((x - 92, y + 92, x + 92, y + 92), fill="black", width=7)
    draw.line((x, y + 180, x - 78, y + 310), fill="black", width=7)
    draw.line((x, y + 180, x + 78, y + 310), fill="black", width=7)
    centered_text(x, y + 385, label, BOLD)

def usecase(cx, cy, label, rx=420, ry=115):
    draw.ellipse((cx - rx, cy - ry, cx + rx, cy + ry), fill="white", outline="black", width=6)
    centered_text(cx, cy, label, FONT)
    return (cx, cy, rx, ry)

def edge(shape, target):
    cx, cy, rx, ry = shape
    dx, dy = target[0] - cx, target[1] - cy
    if dx == 0 and dy == 0:
        return cx, cy
    t = 1 / math.sqrt((dx / rx) ** 2 + (dy / ry) ** 2)
    return (cx + dx * t, cy + dy * t)

def line(p1, p2, dashed=False, width=5):
    x1, y1 = p1
    x2, y2 = p2
    if not dashed:
        draw.line((x1, y1, x2, y2), fill="black", width=width)
        return
    dx, dy = x2 - x1, y2 - y1
    length = math.hypot(dx, dy)
    if length == 0:
        return
    ux, uy = dx / length, dy / length
    current = 0
    while current < length:
        stop = min(current + 42, length)
        draw.line((x1 + ux * current, y1 + uy * current,
                   x1 + ux * stop, y1 + uy * stop), fill="black", width=width)
        current = stop + 26

def polyline(points, dashed=False):
    for a, b in zip(points, points[1:]):
        line(a, b, dashed=dashed)

def arrow_head(p1, p2, hollow=False):
    dx, dy = p2[0] - p1[0], p2[1] - p1[1]
    angle = math.atan2(dy, dx)
    size = 44
    left = (p2[0] - size * math.cos(angle - 0.42), p2[1] - size * math.sin(angle - 0.42))
    right = (p2[0] - size * math.cos(angle + 0.42), p2[1] - size * math.sin(angle + 0.42))
    if hollow:
        draw.polygon((p2, left, right), outline="black", width=5)
    else:
        draw.polygon((p2, left, right), fill="black")

def association(a, b):
    line(a, edge(b, a))

def include(base, included, label="<<include>>", offset=(0, -70)):
    p1 = edge(base, included[:2])
    p2 = edge(included, base[:2])
    line(p1, p2, dashed=True)
    arrow_head(p1, p2)
    centered_text((p1[0] + p2[0]) / 2 + offset[0], (p1[1] + p2[1]) / 2 + offset[1], label, SMALL)

def extend(extension, base, label="<<extend>>", offset=(0, -70)):
    p1 = edge(extension, base[:2])
    p2 = edge(base, extension[:2])
    line(p1, p2, dashed=True)
    arrow_head(p1, p2)
    centered_text((p1[0] + p2[0]) / 2 + offset[0], (p1[1] + p2[1]) / 2 + offset[1], label, SMALL)

def generalization(child, parent):
    line(child, parent)
    arrow_head(child, parent, hollow=True)

def admin_link(shape):
    p = edge(shape, (5100, shape[1]))
    polyline([(4750, 2750), (4750, 2620), (4950, 2620), (4950, p[1]), p])

draw.rectangle((1050, 300, 5120, 3480), outline="black", width=9)
centered_text(3085, 405, "Информационная система службы доставки еды (АС)", BOLD)

base_user = (350, 1650)
customer = (350, 550)
courier = (350, 2600)
admin = (4750, 2900)
actor(*base_user, "Авторизованный\nпользователь")
actor(*customer, "Клиент")
actor(*courier, "Курьер")
actor(*admin, "Администратор")

login = usecase(1650, 700, "Авторизоваться\nв системе")
check_password = usecase(2900, 700, "Проверить пароль\nв зашифрованном виде")
catalog = usecase(1650, 1150, "Просматривать\nкаталог блюд")
search = usecase(2900, 950, "Выполнить поиск\nблюд по параметрам")
sort = usecase(2900, 1200, "Отсортировать записи\nпо цене или названию")
filter_cases = usecase(2900, 1450, "Отфильтровать записи\nпо категории или наличию")
place_order = usecase(1650, 1700, "Оформить заказ\nна доставку")
cart = usecase(2900, 1650, "Сформировать заявку\n(корзину)")
calculate = usecase(2900, 1900, "Проверить доступность\nи рассчитать стоимость")
payment = usecase(2900, 2150, "Выбрать способ оплаты")
card = usecase(4150, 2150, "Ввести реквизиты карты\nи проверить средства")
payment_error = usecase(4150, 2450, "Обработать ошибку оплаты:\nнедостаточно средств")
register = usecase(2900, 2400, "Зарегистрировать заказ\nи сформировать чек")
history = usecase(1650, 2100, "Просматривать историю\nи статусы заказов")
courier_orders = usecase(1650, 2650, "Просматривать назначенные\nзаказы")
deliver = usecase(1650, 3050, "Подтвердить выполнение\nдоставки")
dish_crud = usecase(4150, 700, "Добавлять, редактировать\nи удалять блюда (CRUD)")
user_crud = usecase(4150, 1050, "Управлять учетными записями\nпользователей и курьеров")
assign = usecase(4150, 1400, "Назначать курьеров\nна заказы")
report = usecase(4150, 1750, "Формировать сводную\nаналитическую отчетность")
storage = usecase(4150, 2950, "Сохранять и загружать данные\n(текстовые файлы)")

association(base_user, login)
association(base_user, catalog)
association(customer, place_order)
association(customer, history)
association(courier, courier_orders)
association(courier, deliver)
admin_link(dish_crud)
admin_link(user_crud)
admin_link(assign)
admin_link(report)

generalization(customer, base_user)
generalization(courier, base_user)
polyline([(4750, 2750), (4750, 150), (350, 150), (350, 1600)])
arrow_head((350, 150), (350, 1600), hollow=True)

include(login, check_password)
include(place_order, cart, offset=(-90, -45))
include(place_order, calculate, offset=(0, -45))
include(place_order, payment, offset=(90, -45))
include(place_order, register, offset=(0, 65))
include(register, storage, offset=(0, 0))
include(deliver, storage, offset=(-180, 0))

extend(search, catalog, label="<<extend>>\n[по параметрам]", offset=(0, -35))
extend(sort, catalog, label="<<extend>>\n[сортировка]", offset=(0, 35))
extend(filter_cases, catalog, label="<<extend>>\n[фильтр]", offset=(0, 70))
extend(card, payment, label="<<extend>>\n[выбрана карта]", offset=(0, -110))
extend(payment_error, card, label="<<extend>>\n[недостаточно средств]", offset=(390, 0))

img.save(OUT)
print("USECASE SAVED", OUT)
