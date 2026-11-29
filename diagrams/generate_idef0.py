from pathlib import Path
from math import atan2, cos, sin, pi

from PIL import Image, ImageDraw, ImageFont


WIDTH, HEIGHT = 3000, 1800
OUT_DIR = Path(__file__).resolve().parent
FONT_REGULAR_CANDIDATES = (
    Path("C:/Windows/Fonts/times.ttf"),
    Path("/usr/share/fonts/truetype/msttcorefonts/Times_New_Roman.ttf"),
    Path("/usr/share/fonts/truetype/dejavu/DejaVuSerif.ttf"),
)
FONT_BOLD_CANDIDATES = (
    Path("C:/Windows/Fonts/timesbd.ttf"),
    Path("/usr/share/fonts/truetype/msttcorefonts/Times_New_Roman_Bold.ttf"),
    Path("/usr/share/fonts/truetype/dejavu/DejaVuSerif-Bold.ttf"),
)


def first_existing(paths):
    for path in paths:
        if path.exists():
            return str(path)
    raise FileNotFoundError("Не найден подходящий шрифт Times New Roman или DejaVu Serif")


FONT_REGULAR = first_existing(FONT_REGULAR_CANDIDATES)
FONT_BOLD = first_existing(FONT_BOLD_CANDIDATES)
_font_cache = {}


def font(size, bold=False):
    key = (size, bold)
    if key not in _font_cache:
        _font_cache[key] = ImageFont.truetype(FONT_BOLD if bold else FONT_REGULAR, size)
    return _font_cache[key]


class Diagram:
    def __init__(self, title):
        self.image = Image.new("RGB", (WIDTH, HEIGHT), "white")
        self.draw = ImageDraw.Draw(self.image)
        self.flow_labels = []
        self.text(title, WIDTH // 2, 72, 43, bold=True, record=False)

    def text(self, value, x, y, size=37, bold=False, anchor="mm", record=True):
        assert "\u2014" not in value, "Длинное тире U+2014 запрещено"
        fnt = font(size, bold)
        self.draw.multiline_text(
            (x, y), value, font=fnt, fill="black", anchor=anchor,
            align="center", spacing=7,
        )
        bbox = self.draw.multiline_textbbox(
            (x, y), value, font=fnt, anchor=anchor, align="center", spacing=7,
        )
        assert bbox[0] >= 8 and bbox[2] <= WIDTH - 8, f"Текст выходит за границы: {value}"
        assert bbox[1] >= 8 and bbox[3] <= HEIGHT - 8, f"Текст выходит за границы: {value}"
        if record:
            self.flow_labels.append((value, bbox))
        return bbox

    def block(self, box, title, number, title_size=41, title_y=None):
        x1, y1, x2, y2 = box
        self.draw.rectangle(box, fill="white", outline="black", width=4)
        if title_y is None:
            title_y = y1 + (92 if title.count("\n") < 2 else 112)
        self.text(title, (x1 + x2) // 2, title_y, title_size, bold=True, record=False)
        self.text(number, (x1 + x2) // 2, y2 - 43, 34, bold=True, record=False)

    def arrow(self, points, width=4, head_length=22, head_half_width=11):
        assert len(points) >= 2
        for x, y in points:
            assert 0 <= x <= WIDTH and 0 <= y <= HEIGHT
        self.draw.line(points, fill="black", width=width, joint="curve")
        x2, y2 = points[-1]
        x1, y1 = points[-2]
        angle = atan2(y2 - y1, x2 - x1)
        base_x = x2 - head_length * cos(angle)
        base_y = y2 - head_length * sin(angle)
        left = (
            base_x + head_half_width * cos(angle + pi / 2),
            base_y + head_half_width * sin(angle + pi / 2),
        )
        right = (
            base_x + head_half_width * cos(angle - pi / 2),
            base_y + head_half_width * sin(angle - pi / 2),
        )
        self.draw.polygon([(x2, y2), left, right], fill="black")

    def control(self, x, block_top, label, label_y=230, size=31):
        bbox = self.text(label, x, label_y, size)
        self.arrow([(x, bbox[3] + 32), (x, block_top)])

    def mechanism(self, x, block_bottom, label, label_y=1510, size=31):
        self.arrow([(x, 1725), (x, block_bottom)])
        self.text(label, x + 18, label_y, size, anchor="lm")

    def check_label_overlaps(self):
        for index, (first_text, first) in enumerate(self.flow_labels):
            for second_text, second in self.flow_labels[index + 1:]:
                intersection = (
                    max(first[0], second[0]), max(first[1], second[1]),
                    min(first[2], second[2]), min(first[3], second[3]),
                )
                if intersection[0] < intersection[2] and intersection[1] < intersection[3]:
                    raise AssertionError(f"Наложение подписей: {first_text!r} и {second_text!r}")

    def save(self, filename):
        self.check_label_overlaps()
        self.image.save(OUT_DIR / filename, format="PNG", dpi=(300, 300), optimize=True)


def context_diagram():
    d = Diagram("Контекстная диаграмма A0")
    box = (880, 620, 2120, 1050)
    d.block(box, "Обеспечивать работу\nслужбы доставки еды", "A0", 42, 785)

    d.arrow([(80, 740), (880, 740)])
    d.text("Данные пользователей", 440, 690)
    d.arrow([(80, 900), (880, 900)])
    d.text("Сведения об ассортименте блюд\nи базовых ценах", 440, 830)

    d.control(1040, 620, "Регламент прав доступа\nи саморегистрации", 365)
    d.control(1340, 620, "Правила поиска, расчета скидок,\nожидания и проведения оплаты", 205, 30)
    d.control(1660, 620, "Стандарты обслуживания\nи регламент доставки", 365)
    d.control(1980, 620, "Правила формирования отчетности\nи архивирования", 205, 30)

    d.arrow([(2120, 730), (2930, 730)])
    d.text("Доставленный заказ и чек (отчет)", 2520, 680)
    d.arrow([(2120, 875), (2930, 875)])
    d.text("Сводная аналитическая\nотчетность", 2520, 810)
    d.arrow([(2120, 990), (2930, 990)])
    d.text("Уведомление об отказе /\nошибка оплаты", 2520, 1080)

    d.mechanism(1020, 1050, "Клиент", 1430)
    d.mechanism(1330, 1050, "Администратор", 1430)
    d.mechanism(1640, 1050, "Курьер", 1430)
    d.mechanism(1950, 1050, "Информационная\nсистема (АС)", 1430)
    d.save("idef0_context.png")


def decomposition_a0():
    d = Diagram("Декомпозиция A0")
    d.block((300, 430, 820, 690), "Управлять учетными\nзаписями и каталогом блюд", "A1", 33)
    d.block((1000, 430, 1540, 690), "Формировать и оплачивать\nклиентские заказы", "A2", 34)
    d.block((1720, 790, 2240, 1050), "Организовывать комплектацию\nи доставку заказов", "A3", 32)
    d.block((2340, 1160, 2700, 1460), "Формировать\nсводную отчетность\nи архив данных", "A4", 32, 1270)

    d.arrow([(75, 505), (300, 505)])
    d.text("Данные\nпользователей", 170, 440, 29)
    d.arrow([(75, 605), (300, 605)])
    d.text("Сведения об\nассортименте блюд\nи базовых ценах", 280, 552, 27, anchor="rm")

    d.control(560, 430, "Регламент прав доступа\nи саморегистрации", 315, 30)
    d.control(1270, 430, "Правила поиска, расчета скидок,\nожидания и проведения оплаты", 190, 29)
    d.control(2100, 790, "Стандарты обслуживания\nи регламент доставки", 320, 30)
    d.control(2420, 1160, "Правила формирования отчетности\nи архивирования", 190, 29)

    d.arrow([(820, 500), (1000, 500)])
    d.text("Актуальный каталог\nблюд", 910, 430, 28)
    d.arrow([(820, 600), (1000, 600)])
    d.text("Авторизованная\nсессия клиента", 910, 550, 28)

    d.arrow([(1540, 490), (1640, 490), (1640, 860), (1720, 860)])
    d.text("Сформированный\nи подтвержденный\nзаказ", 1810, 720, 29)
    d.arrow([(1540, 565), (2250, 565), (2250, 1240), (2340, 1240)])
    d.text("Чек заказа (отчет)", 1830, 515, 29)
    d.arrow([(1540, 650), (2940, 650)])
    d.text("Уведомление об отказе /\nошибка оплаты", 2710, 585, 29)

    d.arrow([(2240, 900), (2940, 900)])
    d.text("Доставленный заказ и чек (отчет)", 2690, 850, 28)
    d.arrow([(2240, 990), (2300, 990), (2300, 1370), (2340, 1370)])
    d.text("Данные о\nзакрытой\nдоставке", 2180, 1130, 28)

    d.arrow([(2700, 1300), (2940, 1300)])
    d.text("Сводная\nаналитическая\nотчетность", 2820, 1205, 28)

    d.mechanism(400, 690, "Клиент", 1480, 29)
    d.mechanism(560, 690, "Администратор", 1530, 29)
    d.mechanism(740, 690, "Информационная\nсистема (АС)", 1600, 28)
    d.mechanism(1130, 690, "Клиент", 1510, 29)
    d.mechanism(1400, 690, "Информационная\nсистема (АС)", 1510, 28)
    d.mechanism(1780, 1050, "Курьер", 1480, 29)
    d.mechanism(1910, 1050, "Администратор", 1530, 28)
    d.mechanism(2050, 1050, "Информационная\nсистема (АС)", 1600, 27)
    d.mechanism(2460, 1460, "Администратор", 1530, 27)
    d.mechanism(2600, 1460, "Информационная\nсистема (АС)", 1620, 25)
    d.save("idef0_a0.png")


def decomposition_a2():
    d = Diagram("Декомпозиция A2")
    d.block((300, 430, 860, 690), "Выбирать блюда в каталоге\nи формировать заявку", "A21", 34)
    d.block((1080, 730, 1660, 990), "Проверять корзину и\nрасчет стоимости и ожидания", "A22", 33)
    d.block((1940, 1080, 2580, 1360), "Выбирать способ оплаты,\nпроводить оплату и регистрацию", "A23", 34)

    d.arrow([(75, 510), (300, 510)])
    d.text("Актуальный каталог\nблюд", 170, 440, 29)
    d.arrow([(75, 610), (300, 610)])
    d.text("Авторизованная\nсессия клиента", 170, 560, 29)

    d.control(580, 430, "Правила поиска и фильтрации", 245)
    d.control(1450, 730, "Правила расчета скидок и ожидания", 245)
    d.control(2250, 1080, "Правила проведения оплаты\nи оформления чека", 225)

    d.arrow([(860, 520), (960, 520), (960, 840), (1080, 840)])
    d.text("Сформированная\nзаявка на доставку\n(корзина)", 1160, 625, 29)
    d.arrow([(1660, 810), (1840, 810), (1840, 1170), (1940, 1170)])
    d.text("Рассчитанный заказ\n(счет к оплате)", 2030, 1000, 29)
    d.arrow([(1660, 920), (2940, 920)])
    d.text("Уведомление об отказе\n(позиции недоступны)", 2600, 850, 29)

    d.arrow([(2580, 1150), (2940, 1150)])
    d.text("Сформированный\nи подтвержденный\nзаказ", 2760, 1060, 27)
    d.arrow([(2580, 1240), (2940, 1240)])
    d.text("Чек заказа (отчет)", 2760, 1200, 28)
    d.arrow([(2580, 1330), (2940, 1330)])
    d.text("Ошибка оплаты\n(недостаточно средств на карте)", 2750, 1420, 27)

    d.mechanism(440, 690, "Клиент", 1510, 29)
    d.mechanism(720, 690, "Информационная\nсистема (АС)", 1510, 28)
    d.mechanism(1220, 990, "Клиент", 1510, 29)
    d.mechanism(1510, 990, "Информационная\nсистема (АС)", 1510, 28)
    d.mechanism(2070, 1360, "Клиент", 1570, 28)
    d.mechanism(2430, 1360, "Информационная\nсистема (АС)", 1570, 26)
    d.save("idef0_a2.png")


def decomposition_a23():
    d = Diagram("Декомпозиция A23")
    d.block((300, 420, 900, 680), "Выбирать способ оплаты\nи вводить реквизиты карты", "A231", 34)
    d.block((1100, 740, 1760, 1000), "Проверять средства на карте\nи списывать сумму заказа", "A232", 33)
    d.block((2070, 1060, 2670, 1400), "Регистрировать заказ\nи формировать чек (отчет)", "A233", 34)

    d.arrow([(75, 570), (300, 570)])
    d.text("Рассчитанный заказ\n(счет к оплате)", 165, 495, 28)

    d.control(600, 420, "Правила проведения оплаты", 235)
    d.control(1430, 740, "Правила проверки\nплатежеспособности карты", 225)
    d.control(2370, 1060, "Правила оформления\nотчетности (чека)", 225)

    d.arrow([(900, 480), (1970, 480), (1970, 1120), (2070, 1120)])
    d.text("Заказ с выбранной оплатой\nналичными", 1130, 405, 28)
    d.arrow([(900, 590), (1020, 590), (1020, 830), (1100, 830)])
    d.text("Выбранная оплата\nкартой и реквизиты\nкарты", 1225, 630, 28)

    d.arrow([(1760, 820), (1880, 820), (1880, 1260), (2070, 1260)])
    d.text("Оплаченный картой\nзаказ", 1710, 1060, 28)
    d.arrow([(1760, 930), (2940, 930)])
    d.text("Ошибка оплаты\n(недостаточно средств на карте)", 2670, 855, 27)

    d.arrow([(2670, 1200), (2940, 1200)])
    d.text("Сформированный\nи подтвержденный\nзаказ", 2810, 1090, 26)
    d.arrow([(2670, 1340), (2940, 1340)])
    d.text("Чек заказа", 2810, 1290, 28)

    d.mechanism(450, 680, "Клиент", 1510, 29)
    d.mechanism(750, 680, "Информационная\nсистема (АС)", 1510, 28)
    d.mechanism(1430, 1000, "Информационная система (АС)", 1510, 28)
    d.mechanism(2320, 1400, "Информационная система (АС)", 1570, 27)
    d.save("idef0_a23.png")


def main():
    context_diagram()
    decomposition_a0()
    decomposition_a2()
    decomposition_a23()
    for name in ("idef0_context.png", "idef0_a0.png", "idef0_a2.png", "idef0_a23.png"):
        path = OUT_DIR / name
        with Image.open(path) as image:
            assert image.size == (WIDTH, HEIGHT)
        print(path)


if __name__ == "__main__":
    main()
