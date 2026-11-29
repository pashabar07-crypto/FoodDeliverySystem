#include "DeliverySystemApp.h"

#include "ConsoleUtils.h"
#include "Exceptions.h"
#include "StringUtils.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>

using namespace std;
using namespace FoodDeliverySystem::ConsoleUtils;
namespace fs = std::filesystem;

namespace FoodDeliverySystem {

DeliverySystemApp::DeliverySystemApp()
    : usersRepo("data/users.txt"),
      dishesRepo("data/dishes.txt"),
      ordersRepo("data/orders.txt"),
      promosRepo("data/promocodes.txt") {
}

DeliverySystemApp& DeliverySystemApp::getInstance() {
    static DeliverySystemApp instance;
    return instance;
}

void DeliverySystemApp::initializeData() {
    fs::create_directories("data");
    fs::create_directories("receipts");

    if (!fs::exists("data/users.txt") || fs::file_size("data/users.txt") == 0) {
        usersRepo.add(make_shared<Admin>(1, "admin", User::encryptPassword("admin123"), 5,
            "Администратор Системы", "+375291112233", true));
        usersRepo.add(make_shared<Courier>(2, "courier", User::encryptPassword("courier123"),
            "Велосипед", "Иван Петров", "+375293334455", true, true, 0, 0.0, 0));
        usersRepo.add(make_shared<Customer>(3, "client", User::encryptPassword("client123"),
            "г. Минск, ул. Платонова, д. 39, кв. 10", "Алексей Смирнов", "+375295556677", true, 5.0));
        usersRepo.add(make_shared<Courier>(4, "courier2", User::encryptPassword("courier123"),
            "Автомобиль", "Дмитрий Козлов", "+375297778899", true, true, 0, 0.0, 0));
        usersRepo.saveToFile();
    }

    if (!fs::exists("data/dishes.txt") || fs::file_size("data/dishes.txt") == 0) {
        // 37 блюд в 10 логичных категориях (удобная нумерация по порядку)
        dishesRepo.add(make_shared<Dish>(1, "Комбо Пицца-дуэт", "Комбо-наборы", 38.00, true,
            "Пицца Маргарита, Пицца Пепперони, 2 сока апельсиновых", 1250, 2100, 18, "Хит", 0, 0, 15));
        dishesRepo.add(make_shared<Dish>(2, "Комбо Бургер-ланч", "Комбо-наборы", 19.50, true,
            "Бургер классический, картофель фри, сырный соус, лимонад", 680, 1150, 15, "Хит", 0, 0, 10));
        dishesRepo.add(make_shared<Dish>(3, "Сет Филадельфия Гранд", "Комбо-наборы", 46.00, true,
            "Филадельфия 8шт, Калифорния 8шт, Запеченный с угрем 8шт, соевый соус, имбирь, васаби", 760, 1420, 20, "Хит", 0, 0, 10));
        dishesRepo.add(make_shared<Dish>(4, "Комбо Семейный ужин", "Комбо-наборы", 54.00, true,
            "Пицца 4 Сыра, Паста Карбонара, Салат Цезарь, Чизкейк Нью-Йорк", 1300, 2450, 22, "Новинка", 0, 0, 15));

        dishesRepo.add(make_shared<Dish>(5, "Пицца Маргарита", "Пицца", 18.50, true,
            "томатный соус, моцарелла, базилик, оливковое масло", 480, 960, 15, "", 0, 0, 0));
        dishesRepo.add(make_shared<Dish>(6, "Пицца Пепперони", "Пицца", 22.00, true,
            "томатный соус, моцарелла, пепперони, орегано", 520, 1180, 16, "Хит", 0, 0, 10));
        dishesRepo.add(make_shared<Dish>(7, "Пицца 4 Сыра", "Пицца", 23.50, true,
            "сливочный соус, моцарелла, пармезан, чеддер, дор-блю", 500, 1210, 16, "Хит", 0, 0, 0));
        dishesRepo.add(make_shared<Dish>(8, "Пицца Мясная BBQ", "Пицца", 25.00, true,
            "соус барбекю, говядина, бекон, курица, красный лук, моцарелла, халапеньо", 560, 1340, 18, "Острое", 0, 0, 0));
        dishesRepo.add(make_shared<Dish>(9, "Пицца Груша и Горгонзола", "Пицца", 24.00, true,
            "сливочный соус, моцарелла, горгонзола, груша, грецкий орех, мед", 470, 1020, 16, "Новинка", 0, 0, 0));

        dishesRepo.add(make_shared<Dish>(10, "Бургер классический", "Бургеры", 12.50, true,
            "булочка бриошь, говядина, сыр чеддер, салат, томат, соус", 310, 680, 14, "Хит", 0, 0, 0));
        dishesRepo.add(make_shared<Dish>(11, "Двойной Чизбургер", "Бургеры", 16.50, true,
            "булочка, две котлеты из говядины, двойной чеддер, маринованный огурец, соус", 390, 890, 16, "Хит", 0, 0, 10));
        dishesRepo.add(make_shared<Dish>(12, "Чикен-бургер Криспи", "Бургеры", 11.90, true,
            "булочка, хрустящее куриное филе, айсберг, томат, чесночный соус", 290, 610, 13, "", 0, 0, 0));
        dishesRepo.add(make_shared<Dish>(13, "Трюфельный бургер с беконом", "Бургеры", 17.90, true,
            "булочка бриошь, мраморная говядина, бекон, руккола, трюфельный соус", 350, 840, 16, "Новинка", 0, 0, 0));

        dishesRepo.add(make_shared<Dish>(14, "Ролл Филадельфия классик", "Суши и роллы", 19.50, true,
            "рис, лосось, сливочный сыр, огурец, нори", 270, 520, 14, "Хит", 0, 0, 0));
        dishesRepo.add(make_shared<Dish>(15, "Ролл Калифорния с крабом", "Суши и роллы", 16.50, true,
            "рис, снежный краб, авокадо, огурец, икра тобико", 250, 460, 14, "", 0, 0, 0));
        dishesRepo.add(make_shared<Dish>(16, "Запеченный ролл с угрем", "Суши и роллы", 21.00, true,
            "рис, копченый угорь, сливочный сыр, сырная шапочка, соус унаги, кунжут", 290, 610, 18, "Новинка", 0, 0, 10));
        dishesRepo.add(make_shared<Dish>(17, "Спайси ролл с тунцом", "Суши и роллы", 17.50, true,
            "рис, тунец, огурец, зеленый лук, острый соус спайси", 240, 440, 14, "Острое", 0, 0, 0));

        dishesRepo.add(make_shared<Dish>(18, "Паста Карбонара", "Горячие блюда", 16.90, true,
            "спагетти, бекон, желток, пармезан, сливки, черный перец", 330, 740, 15, "Хит", 0, 0, 0));
        dishesRepo.add(make_shared<Dish>(19, "Стейк из лосося с овощами", "Горячие блюда", 29.00, true,
            "филе лосося на гриле, цукини, брокколи, черри, лимонный соус", 300, 560, 20, "", 0, 0, 0));
        dishesRepo.add(make_shared<Dish>(20, "Курица Терияки с рисом", "Горячие блюда", 15.50, true,
            "куриное филе, соус терияки, рис жасмин, кунжут, зеленый лук", 340, 590, 15, "", 0, 0, 10));
        dishesRepo.add(make_shared<Dish>(21, "Вок Удон с говядиной", "Горячие блюда", 17.50, true,
            "лапша удон, говядина, болгарский перец, морковь, соус чили-чеснок", 360, 670, 14, "Острое", 0, 0, 0));

        dishesRepo.add(make_shared<Dish>(22, "Салат Цезарь с курицей", "Салаты", 14.00, true,
            "ромэн, куриное филе, пармезан, сухарики, черри, соус цезарь", 260, 410, 10, "Хит", 0, 0, 0));
        dishesRepo.add(make_shared<Dish>(23, "Греческий салат с фетой", "Салаты", 12.00, true,
            "томаты, огурцы, сладкий перец, маслины, сыр фета, оливковое масло", 250, 320, 8, "Веган", 0, 0, 0));
        dishesRepo.add(make_shared<Dish>(24, "Боул с авокадо и киноа", "Салаты", 15.00, true,
            "киноа, авокадо, черри, бобы эдамаме, огурец, кунжутный соус", 320, 380, 10, "Веган", 0, 0, 0));

        dishesRepo.add(make_shared<Dish>(25, "Суп Том Ям с креветками", "Супы", 16.00, true,
            "кокосовое молоко, креветки, шампиньоны, лемонграсс, лайм, чили", 380, 390, 18, "Острое", 0, 0, 0));
        dishesRepo.add(make_shared<Dish>(26, "Сырный крем-суп с гренками", "Супы", 11.50, true,
            "сыр чеддер, сливки, картофель, пшеничные гренки", 320, 440, 12, "", 0, 0, 0));
        dishesRepo.add(make_shared<Dish>(27, "Борщ домашний со сметаной", "Супы", 10.90, true,
            "говяжий бульон, свекла, капуста, картофель, сметана, зелень", 400, 360, 12, "Хит", 0, 0, 0));

        dishesRepo.add(make_shared<Dish>(28, "Картофель фри хрустящий", "Закуски и соусы", 6.50, true,
            "картофель, морская соль, кетчуп", 180, 410, 8, "Веган", 0, 0, 0));
        dishesRepo.add(make_shared<Dish>(29, "Куриные стрипсы 6 шт.", "Закуски и соусы", 10.50, true,
            "куриное филе в хрустящей панировке, чесночный соус", 210, 490, 10, "Хит", 0, 0, 0));
        dishesRepo.add(make_shared<Dish>(30, "Сырные палочки 5 шт.", "Закуски и соусы", 9.50, true,
            "моцарелла в панировке, брусничный соус", 200, 520, 9, "", 0, 0, 15));

        dishesRepo.add(make_shared<Dish>(31, "Чизкейк Нью-Йорк", "Десерты", 9.00, true,
            "сливочный сыр, песочное печенье, сливки, ваниль", 150, 430, 5, "Хит", 0, 0, 0));
        dishesRepo.add(make_shared<Dish>(32, "Шоколадный фондан", "Десерты", 10.50, true,
            "темный бельгийский шоколад, сливочное масло, шарик пломбира", 140, 470, 12, "Новинка", 0, 0, 0));
        dishesRepo.add(make_shared<Dish>(33, "Тирамису классический", "Десерты", 9.80, true,
            "сыр маскарпоне, печенье савоярди, эспрессо, какао", 160, 410, 5, "", 0, 0, 0));

        dishesRepo.add(make_shared<Dish>(34, "Сок апельсиновый фреш", "Напитки", 5.50, true,
            "апельсиновый сок прямого отжима", 330, 145, 2, "Веган", 0, 0, 0));
        dishesRepo.add(make_shared<Dish>(35, "Морс клюквенный домашний", "Напитки", 4.50, true,
            "клюква, вода питьевая, сахар", 500, 160, 2, "Веган", 0, 0, 0));
        dishesRepo.add(make_shared<Dish>(36, "Лимонад манго-маракуйя", "Напитки", 6.20, true,
            "пюре манго, маракуйя, газированная вода, мята, лед", 400, 150, 3, "Новинка", 0, 0, 0));
        dishesRepo.add(make_shared<Dish>(37, "Кофе Латте", "Напитки", 5.90, true,
            "эспрессо 100% арабика, взбитое молоко", 300, 135, 4, "", 0, 0, 0));

        dishesRepo.saveToFile();
    }

    if (!fs::exists("data/promocodes.txt") || fs::file_size("data/promocodes.txt") == 0) {
        promosRepo.add(make_shared<PromoCode>(1, "WELCOME10", 10, 20.0, false, true));
        promosRepo.add(make_shared<PromoCode>(2, "STUDENT15", 15, 35.0, false, true));
        promosRepo.add(make_shared<PromoCode>(3, "FREEDEL", 0, 15.0, true, true));
        promosRepo.add(make_shared<PromoCode>(4, "PIZZA20", 20, 45.0, false, true));
        promosRepo.add(make_shared<PromoCode>(5, "VIP25", 25, 70.0, true, true));
        promosRepo.saveToFile();
    }

    if (!fs::exists("data/orders.txt")) {
        ordersRepo.saveToFile();
    }
}

void DeliverySystemApp::loadData() {
    usersRepo.loadFromFile();
    dishesRepo.loadFromFile();
    ordersRepo.loadFromFile();
    promosRepo.loadFromFile();
}

void DeliverySystemApp::saveAll() {
    usersRepo.saveToFile();
    dishesRepo.saveToFile();
    ordersRepo.saveToFile();
    promosRepo.saveToFile();
}

void DeliverySystemApp::run() {
    initializeData();
    loadData();

    bool running = true;
    while (running) {
        clearScreen();
        printBanner("АВТОМАТИЗИРОВАННАЯ СИСТЕМА СЛУЖБЫ ДОСТАВКИ ЕДЫ",
            "37 блюд | Дисконтные карты | Подарки от 45 руб. | Онлайн-трекер");

        printBox("АКЦИИ И ПРОГРАММА ЛОЯЛЬНОСТИ", {
            "1. Скидка 10% на сумму блюд от 50.00 руб. + скидки на блюда дня!",
            "2. Бесплатный ПОДАРОК на выбор при заказе от 45.00 руб.",
            "3. Накопительная скидочная карта: -5% навсегда после 3 заказов!",
            "4. Промокод WELCOME10 (-10% от 20р) и +5.00 бонусных руб. новым клиентам!"
        }, 11);

        cout << '\n';
        printMenuOption(1, "Войти в систему", "Клиент / Курьер / Администратор");
        printMenuOption(2, "Зарегистрироваться как клиент", "скидочная карта + 5.00 бонусов");
        printMenuOption(3, "Посмотреть меню и акции без входа", "гостевой режим");
        printMenuOption(0, "Выйти из программы");
        printDivider();

        int choice = readInt("Выберите действие: ", 0, 3);
        if (choice == 0) {
            running = false;
        } else if (choice == 1) {
            shared_ptr<User> user = authorize();
            if (user) {
                openUserMenu(user);
            } else {
                pauseScreen();
            }
        } else if (choice == 2) {
            registerCustomer();
            pauseScreen();
        } else {
            guestMenuPreview();
        }
    }

    saveAll();
    clearScreen();
    printBanner("ЗАВЕРШЕНИЕ РАБОТЫ", "Все изменения сохранены в файлы данных");
    printSuccess("Работа программы успешно завершена. До свидания!");
}

shared_ptr<User> DeliverySystemApp::authorize() {
    cout << '\n';
    printInfo("Тестовый вход: client/client123 | courier/courier123 | admin/admin123 (0 - назад)");
    for (int attempt = 1; attempt <= 3; ++attempt) {
        string login = readNonEmpty("Логин: ");
        if (login == "0") {
            return nullptr;
        }
        string password = readMasked("Пароль: ");

        for (auto& user : usersRepo.getAll()) {
            if (user->getLogin() == login && user->authenticate(password)) {
                if (!user->getActive()) {
                    printError("Учетная запись заблокирована администратором.");
                    return nullptr;
                }
                printSuccess("Добро пожаловать, " + user->getFullName() +
                    "! Роль: " + user->getRole());
                return user;
            }
        }

        printError("Неверный логин или пароль. Осталось попыток: " + to_string(3 - attempt));
        if (attempt < 3) {
            printInfo("Проверьте английскую раскладку клавиатуры (EN) и Caps Lock.");
        }
    }
    return nullptr;
}

void DeliverySystemApp::registerCustomer() {
    clearScreen();
    printBanner("РЕГИСТРАЦИЯ НОВОГО КЛИЕНТА", "Оформление скидочной карты и начисление бонусов");

    string login = readLogin();
    string passwordHash = User::encryptPassword(readPassword());
    string fullName = readNonEmpty("Ваше имя: ");
    string phone = readPhone("Контактный телефон (например +375291234567): ", false);
    string address = readOptional("Адрес доставки (можно указать позже): ", 80);

    int id = usersRepo.nextId();
    auto created = make_shared<Customer>(id, login, passwordHash, address, fullName, phone, true, 5.0, 0);
    usersRepo.add(created);
    usersRepo.saveToFile();

    printSuccess("Учетная запись клиента \"" + login + "\" создана!");
    printInfo("Выпущена скидочная карта " + created->getCardNumber() + " (-5% после 3 доставленных заказов).");
    printInfo("Начислено 5.00 бонусных руб. Промокод новичка: WELCOME10 (-10% от 20.00 руб.).");
}

void DeliverySystemApp::guestMenuPreview() {
    vector<shared_ptr<Dish>> currentView = dishesRepo.getAll();
    string viewTitle = "ВСЕ МЕНЮ";

    bool working = true;
    while (working) {
        clearScreen();
        printBanner("МЕНЮ ДОСТАВКИ (ГОСТЕВОЙ ПРОСМОТР) - " + viewTitle,
            "Для оформления заказа войдите или зарегистрируйтесь");
        vector<shared_ptr<Dish>> displayed = showDishes(currentView, nullptr);

        printMenuOption(1, "Выбрать категорию блюд", "удобный просмотр по разделам");
        printMenuOption(2, "Показать акции дня и комбо со скидкой");
        printMenuOption(3, "Подробная карточка блюда", "по номеру N из таблицы");
        printMenuOption(4, "Поиск блюд");
        printMenuOption(5, "Сортировка блюд");
        printMenuOption(6, "Фильтрация блюд");
        printMenuOption(7, "Популярные блюда (ТОП)");
        printMenuOption(0, "Вернуться в главное меню");
        printDivider();

        int choice = readInt("Выберите действие: ", 0, 7);
        switch (choice) {
        case 1:
            currentView = chooseCategoryFilter();
            viewTitle = (currentView.size() == dishesRepo.getAll().size() || currentView.empty())
                ? "ВСЕ МЕНЮ" : currentView.front()->getCategory();
            break;
        case 2:
            currentView = dishesRepo.filter([](const shared_ptr<Dish>& d) {
                return d->getDiscountPercent() > 0;
            });
            viewTitle = "АКЦИИ И СКИДКИ";
            break;
        case 3: showDishCard(displayed, nullptr, nullptr); break;
        case 4: searchDishes(nullptr, nullptr); pauseScreen(); break;
        case 5: sortDishes(); currentView = dishesRepo.getAll(); pauseScreen(); break;
        case 6: filterDishes(nullptr); pauseScreen(); break;
        case 7: showPopularDishes(); pauseScreen(); break;
        case 0: working = false; break;
        }
    }
}

void DeliverySystemApp::openUserMenu(shared_ptr<User> user) {
    if (user->getRole() == "Клиент") {
        customerMenu(user);
    } else if (user->getRole() == "Курьер") {
        courierMenu(user);
    } else if (user->getRole() == "Администратор") {
        adminMenu(user);
    } else {
        throw AppException("Неизвестная роль пользователя");
    }
}

void DeliverySystemApp::customerMenu(shared_ptr<User> user) {
    auto customer = dynamic_pointer_cast<Customer>(user);
    shared_ptr<Order> cart;
    bool working = true;

    while (working) {
        clearScreen();
        string cartInfo = (cart && !cart->isEmpty())
            ? (to_string(cart->getDishes().size()) + " поз. (" + money(cart->calculateTotal()) + " руб.)")
            : "пуста";
        string subtitle = customer->getFullName() + " | Карта " + customer->getCardNumber() +
            (customer->hasDiscountCard() ? " (-5%)" : "") +
            " | Бонусы: " + money(customer->getBonusPoints()) +
            " р. | Корзина: " + cartInfo;

        printBanner("ЛИЧНЫЙ КАБИНЕТ КЛИЕНТА", subtitle);
        customer->showMenu();
        printDivider();

        int choice = readInt("Выберите действие: ", 0, 5);
        switch (choice) {
        case 1: menuScreen(*customer, cart); break;
        case 2: cartMenu(*customer, cart); pauseScreen(); break;
        case 3: showCustomerOrders(*customer); pauseScreen(); break;
        case 4: repeatLastOrder(*customer, cart); pauseScreen(); break;
        case 5: customerProfileMenu(*customer); break;
        case 0:
            if (cart && !cart->isEmpty()) {
                if (!readYesNo("В корзине остались неоформленные блюда. Выйти и очистить корзину")) {
                    break;
                }
            }
            working = false;
            break;
        }
    }
}

void DeliverySystemApp::courierMenu(shared_ptr<User> user) {
    auto courier = dynamic_pointer_cast<Courier>(user);
    bool working = true;

    while (working) {
        clearScreen();
        string subtitle = courier->getFullName() + " (" + courier->getVehicle() +
            ") | Смена: " + (courier->isOnShift() ? "На смене" : "Перерыв") +
            " | Доставок: " + to_string(courier->getDeliveredCount()) +
            " | Рейтинг: " + formatRating(courier->getAverageRating(), courier->getRatingCount());

        printBanner("КАБИНЕТ КУРЬЕРА", subtitle);
        courier->showMenu();
        printDivider();

        int choice = readInt("Выберите действие: ", 0, 5);
        switch (choice) {
        case 1: takeCourierOrder(*courier); pauseScreen(); break;
        case 2: showCourierActiveOrders(*courier); pauseScreen(); break;
        case 3: updateCourierDelivery(*courier); pauseScreen(); break;
        case 4:
            courier->setOnShift(!courier->isOnShift());
            usersRepo.saveToFile();
            printSuccess(string("Статус смены изменен: ") +
                (courier->isOnShift() ? "На смене" : "Перерыв"));
            pauseScreen();
            break;
        case 5: showCourierStats(*courier); pauseScreen(); break;
        case 0: working = false; break;
        }
    }
}

void DeliverySystemApp::adminMenu(shared_ptr<User> user) {
    auto admin = dynamic_pointer_cast<Admin>(user);
    bool working = true;

    while (working) {
        clearScreen();
        string subtitle = admin->getFullName() + " | Уровень доступа: " +
            to_string(admin->getAccessLevel()) + " | Сущностей в памяти: " +
            to_string(Entity::getTotalCount());

        printBanner("ПАНЕЛЬ АДМИНИСТРАТОРА", subtitle);
        admin->showMenu();
        printDivider();

        int choice = readInt("Выберите действие: ", 0, 5);
        switch (choice) {
        case 1: adminCatalogMenu(); break;
        case 2: adminOrdersMenu(); break;
        case 3: managePromosMenu(); break;
        case 4: manageUsersMenu(*admin); break;
        case 5: makeSummaryReport(); pauseScreen(); break;
        case 0: working = false; break;
        }
    }
}

void DeliverySystemApp::adminCatalogMenu() {
    bool working = true;
    while (working) {
        clearScreen();
        printBanner("УПРАВЛЕНИЕ КАТАЛОГОМ БЛЮД");
        printMenuOption(1, "Показать все меню");
        printMenuOption(2, "Поиск блюд");
        printMenuOption(3, "Сортировка блюд");
        printMenuOption(4, "Фильтрация блюд");
        printMenuOption(5, "Популярные блюда (ТОП)");
        printMenuOption(6, "Добавить новое блюдо");
        printMenuOption(7, "Редактировать блюдо / акцию / стоп-лист");
        printMenuOption(8, "Удалить блюдо");
        printMenuOption(0, "Назад");
        printDivider();

        int choice = readInt("Выберите действие: ", 0, 8);
        switch (choice) {
        case 1: showDishes(dishesRepo.getAll()); pauseScreen(); break;
        case 2: searchDishes(nullptr, nullptr); pauseScreen(); break;
        case 3: sortDishes(); pauseScreen(); break;
        case 4: filterDishes(nullptr); pauseScreen(); break;
        case 5: showPopularDishes(); pauseScreen(); break;
        case 6: addDish(); pauseScreen(); break;
        case 7: editDish(); break;
        case 8: deleteDish(); pauseScreen(); break;
        case 0: working = false; break;
        }
    }
}

vector<string> DeliverySystemApp::getOrderedCategories() const {
    vector<string> preferred = {
        "Комбо-наборы", "Пицца", "Бургеры", "Суши и роллы",
        "Горячие блюда", "Салаты", "Супы", "Закуски и соусы",
        "Десерты", "Напитки"
    };
    vector<string> result;
    for (const auto& cat : preferred) {
        bool exists = dishesRepo.findFirst([&](const shared_ptr<Dish>& d) {
            return d->getCategory() == cat;
        }) != nullptr;
        if (exists) {
            result.push_back(cat);
        }
    }
    for (const auto& d : dishesRepo.getAll()) {
        if (find(result.begin(), result.end(), d->getCategory()) == result.end()) {
            result.push_back(d->getCategory());
        }
    }
    return result;
}

vector<shared_ptr<Dish>> DeliverySystemApp::chooseCategoryFilter() const {
    clearScreen();
    printBanner("ВЫБОР КАТЕГОРИИ МЕНЮ");

    vector<string> categories = getOrderedCategories();
    vector<pair<string, int>> gridData;
    for (const auto& cat : categories) {
        int count = 0;
        for (const auto& d : dishesRepo.getAll()) {
            if (d->getCategory() == cat) ++count;
        }
        gridData.push_back({cat, count});
    }

    printCategoriesGrid(gridData);
    printMenuOption(0, "Показать все категории сразу (" + to_string(dishesRepo.getAll().size()) + ")");

    int choice = readInt("Выберите номер категории: ", 0, static_cast<int>(categories.size()));
    if (choice == 0) {
        return dishesRepo.getAll();
    }
    string selected = categories[choice - 1];
    return dishesRepo.filter([&](const shared_ptr<Dish>& d) {
        return d->getCategory() == selected;
    });
}

vector<shared_ptr<Dish>> DeliverySystemApp::showDishes(const vector<shared_ptr<Dish>>& dishes,
    const Customer* customer) const {
    vector<shared_ptr<Dish>> ordered;
    if (dishes.empty()) {
        printInfo("Блюда не найдены.");
        return ordered;
    }

    // Сохраняем логичный порядок категорий, чтобы номера № шли строго 1..N подряд
    vector<string> catOrder = getOrderedCategories();
    map<string, vector<shared_ptr<Dish>>> grouped;
    for (const auto& dish : dishes) {
        grouped[dish->getCategory()].push_back(dish);
    }

    vector<pair<string, vector<vector<string>>>> menu;
    int seq = 1;

    auto appendCategory = [&](const string& catName, const vector<shared_ptr<Dish>>& list) {
        vector<vector<string>> rows;
        for (const auto& dish : list) {
            ordered.push_back(dish);

            string title = dish->getName();
            if (customer && customer->isFavorite(dish->getId())) {
                title = "* " + title;
            }
            if (dish->getDiscountPercent() > 0) {
                title += " [АКЦИЯ -" + to_string(dish->getDiscountPercent()) + "%]";
            } else if (!dish->getTag().empty()) {
                title += " [" + dish->getTag() + "]";
            }

            string specs = to_string(dish->getWeightGrams()) + "г / " +
                to_string(dish->getCalories()) + " ккал";
            string ratingText = dish->getRatingCount() > 0
                ? formatRating(dish->getAverageRating(), dish->getRatingCount())
                : "нет";
            string priceStr = money(dish->getFinalPrice());
            if (dish->getDiscountPercent() > 0) {
                priceStr += " (" + money(dish->getPrice()) + ")";
            }

            rows.push_back({
                to_string(seq++),
                title,
                specs,
                ratingText,
                priceStr,
                dish->getAvailability() ? "В наличии" : "Стоп-лист"
            });
        }
        menu.push_back({catName + " (" + to_string(list.size()) + ")", rows});
    };

    for (const auto& cat : catOrder) {
        auto it = grouped.find(cat);
        if (it != grouped.end() && !it->second.empty()) {
            appendCategory(cat, it->second);
            grouped.erase(it);
        }
    }
    for (const auto& rest : grouped) {
        if (!rest.second.empty()) {
            appendCategory(rest.first, rest.second);
        }
    }

    printMenu(cout,
        {"N", "Блюдо", "Порция", "Рейтинг", "Цена, р.", "Статус"},
        {4, 34, 18, 11, 14, 10},
        menu);

    return ordered;
}

void DeliverySystemApp::showDishCard(const vector<shared_ptr<Dish>>& displayed,
    Customer* customer, shared_ptr<Order>* cart) {
    if (displayed.empty()) {
        printInfo("Список блюд пуст.");
        pauseScreen();
        return;
    }

    int num = readInt("Введите N блюда из таблицы (0 - отмена): ",
        0, static_cast<int>(displayed.size()));
    if (num == 0) {
        return;
    }

    shared_ptr<Dish> dish = displayed[num - 1];

    clearScreen();
    printBanner("КАРТОЧКА БЛЮДА N " + to_string(num) + " (ID " + to_string(dish->getId()) + ")",
        dish->getCategory());

    vector<string> lines;
    string titleLine = "Название: " + dish->getName();
    if (!dish->getTag().empty()) {
        titleLine += " [" + dish->getTag() + "]";
    }
    if (customer && customer->isFavorite(dish->getId())) {
        titleLine += " [В ИЗБРАННОМ]";
    }
    lines.push_back(titleLine);

    if (dish->getDiscountPercent() > 0) {
        lines.push_back("Цена по акции (-" + to_string(dish->getDiscountPercent()) + "%): " +
            money(dish->getFinalPrice()) + " руб. (обычная цена: " + money(dish->getPrice()) + " руб.)");
    } else {
        lines.push_back("Цена: " + money(dish->getPrice()) + " руб.");
    }

    lines.push_back("Статус: " + string(dish->getAvailability() ? "Доступно к заказу" : "Временно в стоп-листе"));
    lines.push_back("Вес/объем: " + to_string(dish->getWeightGrams()) + " г/мл | Калорийность: " +
        to_string(dish->getCalories()) + " ккал");
    lines.push_back("Время приготовления на кухне: ~" + to_string(dish->getCookingMinutes()) + " мин.");
    lines.push_back("Рейтинг клиентов: " +
        formatRating(dish->getAverageRating(), dish->getRatingCount()));
    lines.push_back("Состав:");

    string comp = dish->getComposition().empty() ? "не указан" : dish->getComposition();
    for (const auto& line : wrapText(comp, 64)) {
        lines.push_back("  " + line);
    }

    printBox("ПОДРОБНАЯ ИНФОРМАЦИЯ", lines, 11);

    if (customer != nullptr) {
        printMenuOption(1, "Добавить в корзину");
        printMenuOption(2, customer->isFavorite(dish->getId()) ? "Убрать из избранного" : "Добавить в избранное");
        printMenuOption(0, "Назад");
        int action = readInt("Выберите действие: ", 0, 2);
        if (action == 1 && cart != nullptr) {
            addToCart(*customer, *cart, dish);
            return;
        }
        if (action == 2) {
            bool added = customer->toggleFavorite(dish->getId());
            usersRepo.saveToFile();
            printSuccess(added ? "Блюдо добавлено в избранное!" : "Блюдо удалено из избранного.");
            pauseScreen();
        }
        return;
    }
    pauseScreen();
}

void DeliverySystemApp::searchDishes(Customer* customer, shared_ptr<Order>* cart) {
    string query = readNonEmpty("Поиск (название, категория, состав или тег): ");
    auto result = dishesRepo.filter([&](const shared_ptr<Dish>& dish) {
        return StringUtils::containsIgnoreCase(dish->getName(), query) ||
               StringUtils::containsIgnoreCase(dish->getCategory(), query) ||
               StringUtils::containsIgnoreCase(dish->getComposition(), query) ||
               StringUtils::containsIgnoreCase(dish->getTag(), query);
    });
    auto displayed = showDishes(result, customer);
    if (!displayed.empty() && customer != nullptr && cart != nullptr) {
        if (readYesNo("Добавить найденное блюдо в корзину")) {
            addToCartFromList(displayed, *customer, *cart);
        }
    }
}

void DeliverySystemApp::sortDishes() {
    cout << '\n';
    printMenuOption(1, "По названию (А-Я)");
    printMenuOption(2, "Сначала дешевле (цена по возрастанию)");
    printMenuOption(3, "Сначала дороже (цена по убыванию)");
    printMenuOption(4, "По рейтингу (лучшие сверху)");
    printMenuOption(5, "По времени приготовления (быстрее сверху)");
    printMenuOption(0, "Назад");

    int choice = readInt("Вид сортировки: ", 0, 5);
    if (choice == 0) {
        return;
    }

    if (choice == 1) {
        dishesRepo.sort([](const shared_ptr<Dish>& a, const shared_ptr<Dish>& b) {
            return StringUtils::toLowerUtf8(a->getName()) < StringUtils::toLowerUtf8(b->getName());
        });
    } else if (choice == 2) {
        dishesRepo.sort([](const shared_ptr<Dish>& a, const shared_ptr<Dish>& b) {
            return *a < *b;
        });
    } else if (choice == 3) {
        dishesRepo.sort([](const shared_ptr<Dish>& a, const shared_ptr<Dish>& b) {
            return b->getFinalPrice() < a->getFinalPrice();
        });
    } else if (choice == 4) {
        dishesRepo.sort([](const shared_ptr<Dish>& a, const shared_ptr<Dish>& b) {
            return a->getAverageRating() > b->getAverageRating();
        });
    } else {
        dishesRepo.sort([](const shared_ptr<Dish>& a, const shared_ptr<Dish>& b) {
            return a->getCookingMinutes() < b->getCookingMinutes();
        });
    }
    showDishes(dishesRepo.getAll());
}

void DeliverySystemApp::filterDishes(const Customer* customer) const {
    cout << '\n';
    printMenuOption(1, "По категории (выбор из списка)");
    printMenuOption(2, "Только доступные к заказу");
    printMenuOption(3, "Только стоп-лист (недоступные)");
    printMenuOption(4, "По диапазону цены");
    printMenuOption(5, "По тегу (Хит / Веган / Острое / Новинка)");
    printMenuOption(6, "До заданной калорийности (ккал)");
    printMenuOption(7, "Только акционные блюда со скидкой");
    printMenuOption(0, "Назад");

    int choice = readInt("Вид фильтрации: ", 0, 7);
    vector<shared_ptr<Dish>> result;

    if (choice == 1) {
        result = chooseCategoryFilter();
    } else if (choice == 2 || choice == 3) {
        bool available = (choice == 2);
        result = dishesRepo.filter([&](const shared_ptr<Dish>& dish) {
            return dish->getAvailability() == available;
        });
    } else if (choice == 4) {
        double minPrice = readDouble("Цена от, руб.: ", 0, 10000);
        double maxPrice = readDouble("Цена до, руб.: ", minPrice, 10000);
        result = dishesRepo.filter([&](const shared_ptr<Dish>& dish) {
            return dish->getFinalPrice() >= minPrice && dish->getFinalPrice() <= maxPrice;
        });
    } else if (choice == 5) {
        string tagQuery = readNonEmpty("Введите тег (например, Хит, Веган, Острое, Новинка): ");
        result = dishesRepo.filter([&](const shared_ptr<Dish>& dish) {
            return StringUtils::containsIgnoreCase(dish->getTag(), tagQuery);
        });
    } else if (choice == 6) {
        int maxKcal = readInt("Максимум калорий, ккал: ", 1, 10000);
        result = dishesRepo.filter([&](const shared_ptr<Dish>& dish) {
            return dish->getCalories() <= maxKcal;
        });
    } else if (choice == 7) {
        result = dishesRepo.filter([](const shared_ptr<Dish>& dish) {
            return dish->getDiscountPercent() > 0;
        });
    } else {
        return;
    }

    showDishes(result, customer);
}

void DeliverySystemApp::showPopularDishes() const {
    clearScreen();
    printBanner("ПОПУЛЯРНЫЕ БЛЮДА (ТОП ПРОДАЖ)");

    map<string, int> portions;
    for (const auto& order : ordersRepo.getAll()) {
        if (order->getStatus() == "Отменен") {
            continue;
        }
        for (size_t i = 0; i < order->getDishes().size(); ++i) {
            portions[order->getDishes()[i]->getName()] += order->getQuantities()[i];
        }
    }

    if (portions.empty()) {
        printInfo("Данных об активных заказах пока нет.");
        return;
    }

    vector<pair<string, int>> rating(portions.begin(), portions.end());
    sort(rating.begin(), rating.end(),
        [](const pair<string, int>& a, const pair<string, int>& b) { return a.second > b.second; });

    vector<vector<string>> rows;
    int count = min(7, static_cast<int>(rating.size()));
    for (int i = 0; i < count; ++i) {
        shared_ptr<Dish> dish = dishesRepo.findFirst([&](const shared_ptr<Dish>& d) {
            return d->getName() == rating[i].first;
        });
        string price = dish ? (money(dish->getFinalPrice()) + " руб.") : "-";
        string stars = dish ? formatRating(dish->getAverageRating(), dish->getRatingCount()) : "-";
        rows.push_back({to_string(i + 1), rating[i].first, to_string(rating[i].second), price, stars});
    }
    printTable(cout, {"Место", "Блюдо", "Порций", "Цена", "Рейтинг"}, {7, 30, 8, 12, 14}, rows);
}

void DeliverySystemApp::addDish() {
    clearScreen();
    printBanner("ДОБАВЛЕНИЕ НОВОГО БЛЮДА");

    string name = readNonEmpty("Название блюда: ");
    string category = readNonEmpty("Категория: ");
    double price = readDouble("Базовая цена, руб.: ", 0.01, 10000);
    int discountPct = readInt("Акционная скидка на блюдо, % (0 - без скидки): ", 0, 50);
    int weight = readInt("Вес/объем, г (мл): ", 10, 10000);
    int calories = readInt("Калорийность, ккал: ", 0, 10000);
    int cookMin = readInt("Время приготовления, мин.: ", 1, 180);
    string tag = readOptional("Тег (Хит / Острое / Веган / Новинка, Enter - нет): ", 20);
    bool available = readYesNo("Блюдо доступно к заказу");
    string composition = readNonEmpty("Состав блюда: ", 120);

    int id = dishesRepo.nextId();
    dishesRepo.add(make_shared<Dish>(id, name, category, price, available, composition,
        weight, calories, cookMin, tag, 0.0, 0, discountPct));
    dishesRepo.saveToFile();
    printSuccess("Блюдо добавлено с ID " + to_string(id));
}

void DeliverySystemApp::editDish() {
    clearScreen();
    printBanner("РЕДАКТИРОВАНИЕ БЛЮДА");
    vector<shared_ptr<Dish>> displayed = showDishes(dishesRepo.getAll());
    if (displayed.empty()) {
        pauseScreen();
        return;
    }

    int num = readInt("Номер N блюда для редактирования (0 - отмена): ",
        0, static_cast<int>(displayed.size()));
    if (num == 0) {
        return;
    }

    shared_ptr<Dish> dish = displayed[num - 1];
    bool working = true;
    while (working) {
        clearScreen();
        printBanner("РЕДАКТИРОВАНИЕ БЛЮДА (ID " + to_string(dish->getId()) + ")", dish->toString());
        printMenuOption(1, "Название", dish->getName());
        printMenuOption(2, "Категория", dish->getCategory());
        printMenuOption(3, "Базовая цена", money(dish->getPrice()) + " руб.");
        printMenuOption(4, "Акционная скидка", to_string(dish->getDiscountPercent()) + "%");
        printMenuOption(5, "Наличие (стоп-лист)", dish->getAvailability() ? "В наличии" : "Стоп-лист");
        printMenuOption(6, "Состав");
        printMenuOption(7, "Вес, калории, время готовки и тег");
        printMenuOption(0, "Назад");

        int choice = readInt("Что изменить: ", 0, 7);
        try {
            switch (choice) {
            case 1: dish->setName(readNonEmpty("Новое название: ")); break;
            case 2: dish->setCategory(readNonEmpty("Новая категория: ")); break;
            case 3: dish->setPrice(readDouble("Новая цена, руб.: ", 0.01, 10000)); break;
            case 4: dish->setDiscountPercent(readInt("Скидка на блюдо, % (0-50): ", 0, 50)); break;
            case 5: dish->setAvailability(!dish->getAvailability()); break;
            case 6: dish->setComposition(readNonEmpty("Новый состав: ", 120)); break;
            case 7:
                dish->setWeightGrams(readInt("Новый вес, г: ", 10, 10000));
                dish->setCalories(readInt("Новая калорийность, ккал: ", 0, 10000));
                dish->setCookingMinutes(readInt("Новое время приготовления, мин.: ", 1, 180));
                dish->setTag(readOptional("Новый тег (Enter - убрать): ", 20));
                break;
            case 0: working = false; break;
            }

            if (working) {
                dishesRepo.saveToFile();
                printSuccess("Изменения сохранены.");
                pauseScreen();
            }
        } catch (const AppException& error) {
            printError(error.what());
            pauseScreen();
        }
    }
}

void DeliverySystemApp::deleteDish() {
    clearScreen();
    printBanner("УДАЛЕНИЕ БЛЮДА");
    vector<shared_ptr<Dish>> displayed = showDishes(dishesRepo.getAll());
    if (displayed.empty()) {
        return;
    }

    int num = readInt("Номер N блюда для удаления (0 - отмена): ",
        0, static_cast<int>(displayed.size()));
    if (num == 0) {
        return;
    }

    shared_ptr<Dish> dish = displayed[num - 1];
    if (readYesNo("Удалить блюдо \"" + dish->getName() + "\"")) {
        dishesRepo.removeById(dish->getId());
        dishesRepo.saveToFile();
        printSuccess("Блюдо удалено. Сведения в оформленных ранее заказах сохранены.");
    }
}

string DeliverySystemApp::chooseExcluded(const Dish& dish) const {
    vector<string> parts = StringUtils::split(dish.getComposition(), ',');
    for (auto& part : parts) {
        part = StringUtils::trim(part);
    }
    if (parts.size() < 2) {
        return "";
    }

    cout << "Состав блюда:";
    for (size_t i = 0; i < parts.size(); ++i) {
        cout << " [" << (i + 1) << "] " << parts[i];
    }
    cout << '\n';

    string answer = readLine("Номера ингредиентов, которые убрать через запятую (Enter - оставить все): ");
    if (answer.empty()) {
        return "";
    }

    string result;
    for (const auto& number : StringUtils::split(answer, ',')) {
        int index = 0;
        if (!StringUtils::toInt(StringUtils::trim(number), index) ||
            index < 1 || index > static_cast<int>(parts.size())) {
            printError("Неверный номер ингредиента. Блюдо добавлено без исключений.");
            return "";
        }
        if (!result.empty()) {
            result += ", ";
        }
        result += parts[index - 1];
    }
    return result;
}

void DeliverySystemApp::recalculateCart(const Customer& customer, Order& cart) const {
    cart.recalculateTotals(
        findPromoByCode(cart.getPromoCode()),
        "",
        customer.getCardDiscountPercent()
    );
}

void DeliverySystemApp::menuScreen(Customer& customer, shared_ptr<Order>& cart) {
    // По умолчанию открываем с удобного выбора категории, чтобы не перегружать экран
    vector<shared_ptr<Dish>> currentView = dishesRepo.getAll();
    string viewTitle = "ВСЕ МЕНЮ";

    bool working = true;
    while (working) {
        clearScreen();
        printBanner("КАТАЛОГ БЛЮД - " + viewTitle,
            string(customer.hasDiscountCard() ? "Карта -5% активна | " : "") +
            "Подарок от 45р | Скидка 10% от 50р | Беспл. доставка от 60р");

        vector<shared_ptr<Dish>> displayed = showDishes(currentView, &customer);

        if (cart && !cart->isEmpty()) {
            recalculateCart(customer, *cart);
            printInfo("В корзине: " + to_string(cart->getDishes().size()) +
                " поз. | Сумма к оплате: " + money(cart->calculateTotal()) + " руб.");
        }

        printMenuOption(1, "Выбрать категорию блюд", "удобный просмотр по разделам");
        printMenuOption(2, "Добавить блюдо в корзину", "по номеру N из таблицы");
        printMenuOption(3, "Карточка блюда / Избранное", "состав, ккал, рейтинг, добавить в избранное");
        printMenuOption(4, "Показать акции дня и комбо со скидкой");
        printMenuOption(5, "Показать мои избранные блюда");
        printMenuOption(6, "Поиск блюд по названию или составу");
        printMenuOption(7, "Сортировка и фильтрация");
        printMenuOption(8, "Популярные блюда (ТОП)");
        printMenuOption(0, "Назад");
        printDivider();

        int choice = readInt("Выберите действие: ", 0, 8);
        switch (choice) {
        case 1: {
            currentView = chooseCategoryFilter();
            viewTitle = (currentView.size() == dishesRepo.getAll().size() || currentView.empty())
                ? "ВСЕ МЕНЮ" : currentView.front()->getCategory();
            break;
        }
        case 2: addToCartFromList(displayed, customer, cart); break;
        case 3: showDishCard(displayed, &customer, &cart); break;
        case 4:
            currentView = dishesRepo.filter([](const shared_ptr<Dish>& d) {
                return d->getDiscountPercent() > 0;
            });
            viewTitle = "АКЦИИ ДНЯ И КОМБО";
            break;
        case 5:
            currentView = dishesRepo.filter([&](const shared_ptr<Dish>& d) {
                return customer.isFavorite(d->getId());
            });
            viewTitle = "ИЗБРАННЫЕ БЛЮДА";
            break;
        case 6: searchDishes(&customer, &cart); pauseScreen(); break;
        case 7: {
            printMenuOption(1, "Сортировка");
            printMenuOption(2, "Фильтрация");
            printMenuOption(0, "Отмена");
            int sf = readInt("Выберите действие: ", 0, 2);
            if (sf == 1) {
                sortDishes();
                currentView = dishesRepo.getAll();
                viewTitle = "ОТСОРТИРОВАННОЕ МЕНЮ";
            } else if (sf == 2) {
                filterDishes(&customer);
            }
            pauseScreen();
            break;
        }
        case 8: showPopularDishes(); pauseScreen(); break;
        case 0: working = false; break;
        }
    }
}

void DeliverySystemApp::addToCartFromList(const vector<shared_ptr<Dish>>& displayed,
    Customer& customer, shared_ptr<Order>& cart) {
    if (displayed.empty()) {
        printInfo("Нет блюд для добавления.");
        pauseScreen();
        return;
    }

    int num = readInt("Введите N блюда из таблицы (0 - отмена): ",
        0, static_cast<int>(displayed.size()));
    if (num == 0) {
        return;
    }
    addToCart(customer, cart, displayed[num - 1]);
}

void DeliverySystemApp::addToCart(Customer& customer, shared_ptr<Order>& cart, shared_ptr<Dish> preselected) {
    shared_ptr<Dish> dish = preselected;
    if (!dish) {
        return;
    }

    if (!dish->getAvailability()) {
        printError("Блюдо \"" + dish->getName() + "\" сейчас находится в стоп-листе.");
        pauseScreen();
        return;
    }

    int quantity = readInt("Количество порций (1-" + to_string(Order::maxQuantityPerDish) + "): ",
        1, Order::maxQuantityPerDish);
    string without = chooseExcluded(*dish);

    if (!cart) {
        cart = make_shared<Order>(ordersRepo.nextId(), customer.getId());
        cart->setDeliveryAddress(customer.getAddress());
        cart->setContactPhone(customer.getPhone());
    }

    try {
        if (quantity == 1 && without.empty()) {
            *cart += dish; // Использование перегруженного оператора +=
        } else {
            cart->addDish(dish, quantity, without);
        }
        recalculateCart(customer, *cart);
        printSuccess("Добавлено в корзину: " + dish->getName() + " x" + to_string(quantity));
    } catch (const AppException& error) {
        printError(string("Отказ: ") + error.what());
    }
    pauseScreen();
}

void DeliverySystemApp::showCart(const Customer& customer, const Order& order) const {
    if (order.isEmpty()) {
        printInfo("Корзина пуста.");
        return;
    }

    vector<vector<string>> rows;
    for (size_t i = 0; i < order.getDishes().size(); ++i) {
        const auto& dish = order.getDishes()[i];
        int quantity = order.getQuantities()[i];
        double unitPrice = dish->getFinalPrice();
        string excl = order.getExcluded()[i].empty() ? "-" : ("без: " + order.getExcluded()[i]);
        rows.push_back({
            to_string(i + 1),
            dish->getName(),
            excl,
            to_string(quantity),
            money(unitPrice),
            money(unitPrice * quantity)
        });
    }

    printTable(cout,
        {"N", "Блюдо", "Исключить", "Кол-во", "Цена", "Сумма"},
        {4, 28, 20, 7, 8, 9},
        rows);

    double subtotal = order.calculateSubtotal();
    double afterDiscounts = max(0.0, subtotal - order.calculateDiscount());

    // Прогресс-бары маркетинговых порогов (подарок и бесплатная доставка)
    if (subtotal < Order::giftThreshold) {
        printProgressBar("До ПОДАРКА к заказу:     ", subtotal, Order::giftThreshold);
    } else if (order.getGiftItem().empty()) {
        printSuccess("Вам доступен БЕСПЛАТНЫЙ ПОДАРОК к заказу! Выберите его в пункте [6].");
    } else {
        printSuccess("Подарок в заказе: " + order.getGiftItem() + " (0.00 руб.)");
    }

    if (order.calculateDelivery() > 0) {
        printProgressBar("До беспл. доставки:      ", afterDiscounts, Order::freeDeliveryThreshold);
    }

    vector<string> summary;
    summary.push_back("Стоимость блюд:       " + money(subtotal) + " руб.");
    if (order.getAutoDiscount() > 0) {
        summary.push_back("Скидка 10% (от 50р): -" + money(order.getAutoDiscount()) + " руб.");
    }
    if (order.getLoyaltyDiscount() > 0) {
        summary.push_back("Скидочная карта (-" + to_string(customer.getCardDiscountPercent()) +
            "%): -" + money(order.getLoyaltyDiscount()) + " руб.");
    }
    if (!order.getPromoCode().empty()) {
        summary.push_back("Промокод " + order.getPromoCode() + ":       -" + money(order.getPromoDiscount()) + " руб.");
    }
    if (order.getBonusUsed() > 0) {
        summary.push_back("Списание бонусов:    -" + money(order.getBonusUsed()) + " руб.");
    }
    summary.push_back("Доставка:             " +
        (order.calculateDelivery() == 0.0 ? string("Бесплатно (0.00 руб.)") : (money(order.calculateDelivery()) + " руб.")));
    if (order.getCourierTip() > 0) {
        summary.push_back("Чаевые курьеру:       +" + money(order.getCourierTip()) + " руб.");
    }
    summary.push_back("ИТОГО К ОПЛАТЕ:       " + money(order.calculateTotal()) + " руб.");
    summary.push_back("Примерное ожидание:   ~" + to_string(order.getEstimatedMinutes()) + " мин.");

    printBox("РАСЧЕТ ЗАКАЗА", summary, 11);

    vector<string> deliveryInfo;
    deliveryInfo.push_back("Адрес: " + (order.getDeliveryAddress().empty() ? "НЕ УКАЗАН" : order.getDeliveryAddress()));
    deliveryInfo.push_back("Телефон: " + (order.getContactPhone().empty() ? "НЕ УКАЗАН" : order.getContactPhone()));
    deliveryInfo.push_back("Время: " + order.getDeliveryTimeSlot() +
        " | Приборы: " + to_string(order.getCutleryCount()) + " компл. | Бесконтактно: " +
        string(order.isContactless() ? "Да" : "Нет"));
    if (!order.getComment().empty()) {
        deliveryInfo.push_back("Комментарий: " + order.getComment());
    }
    printBox("ПАРАМЕТРЫ ДОСТАВКИ", deliveryInfo, 8);
}

void DeliverySystemApp::quickUpsellToCart(Customer& customer, shared_ptr<Order>& cart) {
    clearScreen();
    printBanner("НЕ ЗАБУДЬТЕ ДОБАВИТЬ К ЗАКАЗУ", "Популярные напитки, закуски и десерты");

    auto suggestions = dishesRepo.filter([](const shared_ptr<Dish>& d) {
        return d->getAvailability() &&
               (d->getCategory() == "Напитки" ||
                d->getCategory() == "Закуски и соусы" ||
                d->getCategory() == "Десерты");
    });
    auto displayed = showDishes(suggestions, &customer);
    addToCartFromList(displayed, customer, cart);
}

void DeliverySystemApp::chooseOrderGift(Order& cart) {
    if (cart.calculateSubtotal() + 0.000001 < Order::giftThreshold) {
        printWarning("Подарок становится доступен при сумме блюд от " +
            money(Order::giftThreshold) + " руб. Осталось добавить на " +
            money(Order::giftThreshold - cart.calculateSubtotal()) + " руб.");
        pauseScreen();
        return;
    }

    clearScreen();
    printBanner("ВЫБОР БЕСПЛАТНОГО ПОДАРКА К ЗАКАЗУ", "Сумма блюд >= " + money(Order::giftThreshold) + " руб.");
    vector<string> gifts = {
        "Соус сырный фирменный (50 г)",
        "Морс клюквенный (250 мл)",
        "Шоколадное печенье с предсказанием",
        "Соус чесночный + салфетки"
    };
    for (size_t i = 0; i < gifts.size(); ++i) {
        printMenuOption(static_cast<int>(i + 1), gifts[i], "0.00 руб.");
    }
    printMenuOption(0, "Отмена");

    int choice = readInt("Выберите подарок: ", 0, static_cast<int>(gifts.size()));
    if (choice > 0) {
        cart.setGiftItem(gifts[choice - 1]);
        printSuccess("Подарок добавлен: " + gifts[choice - 1]);
        pauseScreen();
    }
}

void DeliverySystemApp::configureDeliveryDetails(Customer& customer, Order& cart) {
    bool editing = true;
    while (editing) {
        clearScreen();
        printBanner("ПАРАМЕТРЫ ДОСТАВКИ");
        printMenuOption(1, "Адрес доставки", cart.getDeliveryAddress().empty() ? "не указан" : cart.getDeliveryAddress());
        printMenuOption(2, "Телефон получателя", cart.getContactPhone().empty() ? "не указан" : cart.getContactPhone());
        printMenuOption(3, "Время доставки", cart.getDeliveryTimeSlot());
        printMenuOption(4, "Количество приборов", to_string(cart.getCutleryCount()) + " компл.");
        printMenuOption(5, "Бесконтактная доставка", cart.isContactless() ? "Да" : "Нет");
        printMenuOption(6, "Комментарий кухне/курьеру", cart.getComment().empty() ? "нет" : cart.getComment());
        printMenuOption(7, "Чаевые курьеру", money(cart.getCourierTip()) + " руб.");
        printMenuOption(0, "Готово");

        int choice = readInt("Выберите параметр: ", 0, 7);
        switch (choice) {
        case 1:
            cart.setDeliveryAddress(readDeliveryAddress(customer));
            break;
        case 2: {
            string phone = readPhone("Телефон для курьера: ", false);
            cart.setContactPhone(phone);
            if (phone != customer.getPhone() && readYesNo("Сохранить этот телефон в профиль")) {
                customer.setPhone(phone);
                usersRepo.saveToFile();
            }
            break;
        }
        case 3: {
            printMenuOption(1, "Как можно быстрее (~" + to_string(cart.getEstimatedMinutes()) + " мин.)");
            printMenuOption(2, "Ко времени (указать время, например 19:30)");
            int tChoice = readInt("Выберите вариант: ", 1, 2);
            if (tChoice == 1) {
                cart.setDeliveryTimeSlot("Как можно быстрее");
            } else {
                string tStr = readNonEmpty("Укажите желаемое время доставки (например, 19:30): ", 30);
                cart.setDeliveryTimeSlot("Ко времени: " + tStr);
            }
            break;
        }
        case 4:
            cart.setCutleryCount(readInt("Количество комплектов приборов (0 - не нужны): ", 0, 50));
            break;
        case 5:
            cart.setContactless(readYesNo("Оставить заказ у двери (бесконтактная доставка)"));
            break;
        case 6:
            cart.setComment(readOptional("Комментарий (домофон, этаж, подъезд, Enter - очистить): ", 80));
            break;
        case 7:
            cart.setCourierTip(readDouble("Чаевые курьеру, руб. (0 - без чаевых): ", 0, 500));
            break;
        case 0:
            editing = false;
            break;
        }
    }
}

void DeliverySystemApp::applyPromoToCart(Customer& customer, Order& cart) {
    clearScreen();
    printBanner("ПРОМОКОДЫ");

    vector<shared_ptr<PromoCode>> activePromos = promosRepo.filter([](const shared_ptr<PromoCode>& p) {
        return p->getActive();
    });
    if (!activePromos.empty()) {
        printInfo("Доступные промокоды сегодня:");
        for (const auto& p : activePromos) {
            cout << "  - " << *p << '\n';
        }
        cout << '\n';
    }

    if (!cart.getPromoCode().empty()) {
        printInfo("Сейчас применен промокод: " + cart.getPromoCode());
        if (readYesNo("Удалить текущий промокод")) {
            cart.clearPromo();
            recalculateCart(customer, cart);
            printSuccess("Промокод снят.");
            pauseScreen();
            return;
        }
    }

    string code = StringUtils::toUpperAscii(readOptional("Введите промокод (Enter - отмена): ", 20));
    if (code.empty()) {
        return;
    }

    shared_ptr<PromoCode> promo = findPromoByCode(code);
    try {
        cart.applyPromo(promo);
        recalculateCart(customer, cart);
        printSuccess("Промокод " + promo->getCode() + " успешно применен!");
    } catch (const AppException& error) {
        printError(error.what());
    }
    pauseScreen();
}

void DeliverySystemApp::cartMenu(Customer& customer, shared_ptr<Order>& cart) {
    while (true) {
        clearScreen();
        printBanner("КОРЗИНА И ОФОРМЛЕНИЕ ЗАКАЗА");
        if (!cart || cart->isEmpty()) {
            printInfo("Корзина пуста. Перейдите в меню блюд, чтобы добавить позиции.");
            return;
        }

        recalculateCart(customer, *cart);
        showCart(customer, *cart);

        printMenuOption(1, "Изменить количество позиции");
        printMenuOption(2, "Изменить исключенные ингредиенты");
        printMenuOption(3, "Удалить позицию / Очистить корзину");
        printMenuOption(4, "Дополнить заказ", "быстро добавить напиток, закуску или десерт");
        printMenuOption(5, "Применить / снять промокод");
        printMenuOption(6, "Выбрать БЕСПЛАТНЫЙ подарок", "доступен от 45.00 руб.");
        printMenuOption(7, "Настроить адрес, телефон, время, приборы и чаевые");
        printMenuOption(8, "Перейти к оплате и оформить заказ");
        printMenuOption(0, "Назад");
        printDivider();

        int choice = readInt("Выберите действие: ", 0, 8);
        if (choice == 0) {
            return;
        }

        if (choice == 1) {
            int num = readInt("Номер позиции N (0 - отмена): ", 0, static_cast<int>(cart->getDishes().size()));
            if (num > 0) {
                int newQty = readInt("Новое количество (1-" + to_string(Order::maxQuantityPerDish) + "): ",
                    1, Order::maxQuantityPerDish);
                cart->updatePositionQuantity(num - 1, newQty);
                recalculateCart(customer, *cart);
                printSuccess("Количество обновлено.");
                pauseScreen();
            }
            continue;
        }

        if (choice == 2) {
            int num = readInt("Номер позиции N (0 - отмена): ", 0, static_cast<int>(cart->getDishes().size()));
            if (num > 0) {
                string excl = chooseExcluded(*(*cart)[num - 1]); // Использование operator[]
                cart->updatePositionExcluded(num - 1, excl);
                printSuccess("Состав позиции обновлен.");
                pauseScreen();
            }
            continue;
        }

        if (choice == 3) {
            printMenuOption(1, "Удалить одну позицию по номеру N");
            printMenuOption(2, "Очистить всю корзину");
            printMenuOption(0, "Отмена");
            int delChoice = readInt("Выберите действие: ", 0, 2);
            if (delChoice == 1) {
                int num = readInt("Номер позиции N: ", 1, static_cast<int>(cart->getDishes().size()));
                if (cart->removePosition(num - 1)) {
                    recalculateCart(customer, *cart);
                    printSuccess("Позиция удалена.");
                    pauseScreen();
                }
            } else if (delChoice == 2 && readYesNo("Очистить всю корзину")) {
                cart.reset();
                printSuccess("Корзина очищена.");
                return;
            }
            continue;
        }

        if (choice == 4) {
            quickUpsellToCart(customer, cart);
            continue;
        }

        if (choice == 5) {
            applyPromoToCart(customer, *cart);
            continue;
        }

        if (choice == 6) {
            chooseOrderGift(*cart);
            continue;
        }

        if (choice == 7) {
            configureDeliveryDetails(customer, *cart);
            continue;
        }

        // Оформление и оплата
        if (cart->getDeliveryAddress().empty()) {
            cart->setDeliveryAddress(readDeliveryAddress(customer));
        }
        if (cart->getContactPhone().empty()) {
            string phone = readPhone("Контактный телефон для курьера: ", false);
            cart->setContactPhone(phone);
            if (customer.getPhone().empty()) {
                customer.setPhone(phone);
                usersRepo.saveToFile();
            }
        }

        if (!checkoutOrder(customer, cart)) {
            continue;
        }

        ordersRepo.add(cart);
        ordersRepo.saveToFile();
        usersRepo.saveToFile();
        writeReceipt(*cart);
        printSuccess("Заказ #" + to_string(cart->getId()) +
            " оформлен! Чек сохранен в receipts/order_" + to_string(cart->getId()) + ".txt");
        cart.reset();
        return;
    }
}

bool DeliverySystemApp::checkoutOrder(Customer& customer, shared_ptr<Order> order) {
    while (true) {
        clearScreen();
        recalculateCart(customer, *order);

        printBanner("ОПЛАТА ЗАКАЗА #" + to_string(order->getId()),
            "К оплате: " + money(order->calculateTotal()) + " руб. | Ваши бонусы: " +
            money(customer.getBonusPoints()) + " руб.");

        if (customer.getBonusPoints() > 0 && order->getBonusUsed() == 0) {
            if (readYesNo("Списать доступные бонусы (" + money(customer.getBonusPoints()) + " руб.)")) {
                double maxUse = min(customer.getBonusPoints(), order->calculateTotalBeforeTip());
                order->setBonusUsed(maxUse);
            }
        }

        double toPay = order->calculateTotal();
        if (toPay <= 0.000001) {
            printInfo("Вся сумма заказа покрыта бонусными баллами!");
            if (readYesNo("Подтвердить оформление заказа с оплатой бонусами")) {
                customer.useBonuses(order->getBonusUsed());
                order->setPayment(make_unique<BonusPayment>(order->getBonusUsed()));
                order->payOrder();
                cout << '\n' << *order;
                return true;
            }
            order->setBonusUsed(0.0);
            return false;
        }

        cout << '\n';
        printInfo("Итого к оплате: " + money(toPay) + " руб.");
        printMenuOption(1, "Наличные курьеру", "можно указать сумму для сдачи");
        printMenuOption(2, "Банковская карта", "учебная онлайн-симуляция");
        printMenuOption(3, "Сбросить списание бонусов");
        printMenuOption(0, "Вернуться в корзину");
        printDivider();

        int method = readInt("Выберите способ оплаты: ", 0, 3);
        if (method == 0) {
            if (order->getBonusUsed() > 0) {
                order->setBonusUsed(0.0);
            }
            return false;
        }
        if (method == 3) {
            order->setBonusUsed(0.0);
            continue;
        }

        try {
            if (method == 1) {
                double changeFrom = 0.0;
                if (readYesNo("Потребуется ли сдача с крупной купюры")) {
                    changeFrom = readDouble("С какой суммы подготовить сдачу, руб.: ", 0.01, 100000);
                }
                order->setPayment(make_unique<CashPayment>(changeFrom));
            } else {
                string cardNumber = readNonEmpty("Введите номер карты (16 цифр без пробелов): ");
                double funds = readDouble("Остаток на карте для симуляции, руб.: ", 0, 1000000);
                order->setPayment(make_unique<CardPayment>(cardNumber, funds));
            }

            if (order->payOrder()) {
                if (order->getBonusUsed() > 0) {
                    customer.useBonuses(order->getBonusUsed());
                }
                printSuccess("Оплата выполнена успешно!");
                cout << '\n' << *order;
                return true;
            }
        } catch (const InsufficientFundsException& error) {
            printError("Ошибка оплаты: требуется " + money(error.getRequiredAmount()) +
                " руб., доступно " + money(error.getAvailableFunds()) + " руб.");
            printInfo("Заказ не оформлен. Попробуйте другую карту или оплату наличными.");
            pauseScreen();
        } catch (const AppException& error) {
            printError(string("Ошибка оплаты: ") + error.what());
            pauseScreen();
        }
    }
}

void DeliverySystemApp::repeatLastOrder(Customer& customer, shared_ptr<Order>& cart) {
    clearScreen();
    printBanner("ПОВТОР ПРОШЛОГО ЗАКАЗА");

    vector<shared_ptr<Order>> orders = ordersRepo.filter([&](const shared_ptr<Order>& order) {
        return order->getCustomerId() == customer.getId();
    });
    if (orders.empty()) {
        printInfo("У вас еще нет оформленных заказов.");
        return;
    }

    printOrders(orders);
    int orderId = readInt("Введите ID заказа для повтора (0 - последний заказ): ", 0, 1000000);
    shared_ptr<Order> chosen = orders.back();
    if (orderId != 0) {
        chosen = nullptr;
        for (const auto& o : orders) {
            if (o->getId() == orderId) {
                chosen = o;
                break;
            }
        }
        if (!chosen) {
            printError("Заказ с таким ID не найден среди ваших заказов.");
            return;
        }
    }

    if (!cart) {
        cart = make_shared<Order>(ordersRepo.nextId(), customer.getId());
        cart->setDeliveryAddress(customer.getAddress());
        cart->setContactPhone(customer.getPhone());
    }

    int skipped = 0;
    int added = 0;
    for (size_t i = 0; i < chosen->getDishes().size(); ++i) {
        shared_ptr<Dish> dish = dishesRepo.findById(chosen->getDishes()[i]->getId());
        if (!dish) {
            dish = dishesRepo.findFirst([&](const shared_ptr<Dish>& d) {
                return d->getName() == chosen->getDishes()[i]->getName();
            });
        }
        if (!dish || !dish->getAvailability()) {
            ++skipped;
            continue;
        }
        try {
            cart->addDish(dish, chosen->getQuantities()[i], chosen->getExcluded()[i]);
            ++added;
        } catch (const AppException&) {
            ++skipped;
        }
    }

    if (skipped > 0) {
        printWarning("Пропущено недоступных или превышающих лимит позиций: " + to_string(skipped));
    }
    if (added == 0) {
        printError("Блюда из выбранного заказа сейчас недоступны.");
        return;
    }
    recalculateCart(customer, *cart);
    printSuccess("Позиции (" + to_string(added) + ") добавлены в корзину! Перейдите в раздел Корзина для оплаты.");
}

void DeliverySystemApp::showCustomerOrders(Customer& customer) {
    while (true) {
        clearScreen();
        printBanner("МОИ ЗАКАЗЫ И ТРЕКЕР ДОСТАВКИ", customer.getFullName());

        auto orders = ordersRepo.filter([&](const shared_ptr<Order>& order) {
            return order->getCustomerId() == customer.getId();
        });
        printOrders(orders);
        if (orders.empty()) {
            return;
        }

        int id = readInt("ID заказа для отслеживания / чека / оценки (0 - назад): ", 0, 1000000);
        if (id == 0) {
            return;
        }

        shared_ptr<Order> found;
        for (const auto& order : orders) {
            if (order->getId() == id) {
                found = order;
                break;
            }
        }
        if (!found) {
            printError("Заказ с таким ID не найден среди ваших заказов.");
            pauseScreen();
            continue;
        }

        inspectCustomerOrder(customer, found);
    }
}

void DeliverySystemApp::inspectCustomerOrder(Customer& customer, shared_ptr<Order> order) {
    while (true) {
        clearScreen();
        printBanner("ЗАКАЗ #" + to_string(order->getId()),
            "Клиент: " + customer.getFullName() + " | Оформлен: " + order->getCreatedAt() +
            " | Итого: " + money(order->calculateTotal()) + " руб.");

        printOrderTracker(order->getStatus(), order->getEstimatedMinutes());
        cout << '\n';

        if (order->getCourierId() > 0) {
            auto courier = dynamic_pointer_cast<Courier>(usersRepo.findById(order->getCourierId()));
            if (courier) {
                printBox("НАЗНАЧЕННЫЙ КУРЬЕР", {
                    "Имя: " + courier->getFullName() + " | Транспорт: " + courier->getVehicle(),
                    "Телефон: " + (courier->getPhone().empty() ? "не указан" : courier->getPhone()) +
                    " | Рейтинг: " + formatRating(courier->getAverageRating(), courier->getRatingCount())
                }, 11);
            }
        }

        cout << '\n';
        printMenuOption(1, "Показать полный чек заказа");
        printMenuOption(2, "Отменить заказ", "доступно до передачи курьеру");
        printMenuOption(3, "Оценить заказ и курьера", "после доставки");
        printMenuOption(0, "Назад к списку заказов");
        printDivider();

        int choice = readInt("Выберите действие: ", 0, 3);
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            cout << '\n' << *order;
            pauseScreen();
        } else if (choice == 2) {
            if (order->getStatus() == "Подтвержден" || order->getStatus() == "Готовится") {
                if (readYesNo("Вы действительно хотите отменить заказ #" + to_string(order->getId()))) {
                    order->setStatus("Отменен");
                    refundOrderBonuses(*order);
                    ordersRepo.saveToFile();
                    usersRepo.saveToFile();
                    writeReceipt(*order);
                    printSuccess("Заказ отменен. Использованные бонусы возвращены.");
                    pauseScreen();
                }
            } else {
                printError("Отменить можно только заказ в статусе \"Подтвержден\" или \"Готовится\".");
                pauseScreen();
            }
        } else if (choice == 3) {
            rateDeliveredOrder(order);
            pauseScreen();
        }
    }
}

void DeliverySystemApp::rateDeliveredOrder(shared_ptr<Order> order) {
    if (order->getStatus() != "Доставлен") {
        printError("Оценить можно только уже доставленный заказ.");
        return;
    }
    if (order->getCustomerRating() > 0) {
        printInfo("Вы уже оценили этот заказ на " + to_string(order->getCustomerRating()) + "/5.");
        return;
    }

    int stars = readInt("Оцените качество заказа и доставки (1-5 звезд): ", 1, 5);
    string review = readOptional("Короткий отзыв (Enter - без текста): ", 80);

    order->setCustomerRating(stars, review);

    for (const auto& orderedDish : order->getDishes()) {
        shared_ptr<Dish> catalogDish = dishesRepo.findById(orderedDish->getId());
        if (catalogDish) {
            catalogDish->addRating(stars);
        }
    }
    if (order->getCourierId() > 0) {
        auto courier = dynamic_pointer_cast<Courier>(usersRepo.findById(order->getCourierId()));
        if (courier) {
            courier->addRating(stars);
        }
    }

    dishesRepo.saveToFile();
    usersRepo.saveToFile();
    ordersRepo.saveToFile();
    writeReceipt(*order);
    printSuccess("Спасибо за вашу оценку! Рейтинг блюд и курьера обновлен.");
}

void DeliverySystemApp::customerProfileMenu(Customer& customer) {
    bool working = true;
    while (working) {
        clearScreen();
        printBanner("СКИДОЧНАЯ КАРТА И ПРОФИЛЬ КЛИЕНТА");

        printLoyaltyCard(
            customer.getFullName(),
            customer.getCardNumber(),
            customer.getCompletedOrders(),
            customer.getBonusPoints()
        );
        cout << '\n';

        int totalOrders = 0;
        for (const auto& o : ordersRepo.getAll()) {
            if (o->getCustomerId() == customer.getId()) {
                ++totalOrders;
            }
        }

        printBox("КОНТАКТНЫЕ ДАННЫЕ", {
            "Логин: " + customer.getLogin() + " | Телефон: " +
                (customer.getPhone().empty() ? "не указан" : customer.getPhone()),
            "Адрес по умолчанию: " + (customer.getAddress().empty() ? "не указан" : customer.getAddress()),
            "Оформлено заказов: " + to_string(totalOrders) +
                " | В избранном блюд: " + to_string(customer.getFavoriteIds().size())
        }, 8);

        cout << '\n';
        printMenuOption(1, "Изменить имя");
        printMenuOption(2, "Изменить телефон");
        printMenuOption(3, "Изменить адрес доставки по умолчанию");
        printMenuOption(4, "Сменить пароль");
        printMenuOption(5, "Посмотреть доступные промокоды");
        printMenuOption(0, "Назад");

        int choice = readInt("Выберите действие: ", 0, 5);
        try {
            if (choice == 1) {
                customer.setFullName(readNonEmpty("Новое имя: "));
                usersRepo.saveToFile();
                printSuccess("Имя обновлено.");
                pauseScreen();
            } else if (choice == 2) {
                customer.setPhone(readPhone("Новый телефон: ", false));
                usersRepo.saveToFile();
                printSuccess("Телефон обновлен.");
                pauseScreen();
            } else if (choice == 3) {
                customer.setAddress(readNonEmpty("Новый адрес доставки: "));
                usersRepo.saveToFile();
                printSuccess("Адрес обновлен.");
                pauseScreen();
            } else if (choice == 4) {
                string oldPass = readMasked("Текущий пароль: ");
                if (!customer.authenticate(oldPass)) {
                    printError("Текущий пароль введен неверно.");
                } else {
                    customer.setPassword(readPassword());
                    usersRepo.saveToFile();
                    printSuccess("Пароль успешно изменен.");
                }
                pauseScreen();
            } else if (choice == 5) {
                auto active = promosRepo.filter([](const shared_ptr<PromoCode>& p) { return p->getActive(); });
                showPromos(active);
                pauseScreen();
            } else {
                working = false;
            }
        } catch (const AppException& error) {
            printError(error.what());
            pauseScreen();
        }
    }
}

void DeliverySystemApp::writeReceipt(Order& order) {
    string filename = "receipts/order_" + to_string(order.getId()) + ".txt";
    ofstream out(filename, ios::trunc);
    if (!out.is_open()) {
        throw FileException("Не удалось создать файл чека: " + filename);
    }
    order.saveReceiptReport(out);
    out.close();
    if (out.fail()) {
        throw FileException("Ошибка записи чека: " + filename);
    }
}

void DeliverySystemApp::takeCourierOrder(Courier& courier) {
    clearScreen();
    printBanner("БИРЖА ДОСТУПНЫХ ЗАКАЗОВ");

    if (!courier.isOnShift()) {
        printWarning("Вы сейчас в статусе \"Перерыв\". Включите смену (пункт 4), чтобы брать заказы.");
        return;
    }

    auto available = ordersRepo.filter([](const shared_ptr<Order>& order) {
        return order->getCourierId() == 0 &&
               (order->getStatus() == "Готов к выдаче" ||
                order->getStatus() == "Готовится" ||
                order->getStatus() == "Подтвержден");
    });

    if (available.empty()) {
        printInfo("Свободных заказов для взятия в работу сейчас нет.");
        return;
    }

    vector<vector<string>> rows;
    for (const auto& o : available) {
        rows.push_back({
            to_string(o->getId()),
            o->getDeliveryAddress(),
            to_string(o->getDishes().size()) + " поз.",
            money(o->calculateTotal()) + " р.",
            o->getPaymentType(),
            o->getStatus()
        });
    }
    printTable(cout, {"ID", "Адрес доставки", "Состав", "Сумма", "Оплата", "Статус"},
        {5, 32, 8, 10, 10, 16}, rows);

    int id = readInt("ID заказа, который хотите взять (0 - отмена): ", 0, 1000000);
    if (id == 0) {
        return;
    }

    for (const auto& o : available) {
        if (o->getId() == id) {
            int cardPct = 0;
            if (auto c = dynamic_pointer_cast<Customer>(usersRepo.findById(o->getCustomerId()))) {
                cardPct = c->getCardDiscountPercent();
            }
            o->setCourierId(courier.getId());
            o->setStatus("Назначен курьеру");
            o->recalculateTotals(findPromoByCode(o->getPromoCode()), courier.getVehicle(), cardPct);
            ordersRepo.saveToFile();
            writeReceipt(*o);
            printSuccess("Заказ #" + to_string(id) + " закреплен за вами!");
            return;
        }
    }
    printError("Заказ с таким ID недоступен.");
}

void DeliverySystemApp::showCourierActiveOrders(Courier& courier) const {
    clearScreen();
    printBanner("МОИ АКТИВНЫЕ ДОСТАВКИ", courier.getFullName());

    auto orders = ordersRepo.filter([&](const shared_ptr<Order>& order) {
        return order->getCourierId() == courier.getId() &&
               order->getStatus() != "Доставлен" &&
               order->getStatus() != "Отменен";
    });

    if (orders.empty()) {
        printInfo("У вас нет активных доставок.");
        return;
    }

    for (const auto& o : orders) {
        string clientInfo = userDisplayName(o->getCustomerId()) + " | Тел.: " +
            (o->getContactPhone().empty() ? userPhone(o->getCustomerId()) : o->getContactPhone());
        string payNote = o->getPaymentDetails();
        if (o->getPaymentType() == "Наличные") {
            payNote += " -> К ПОЛУЧЕНИЮ: " + money(o->calculateTotal()) + " руб.";
            if (o->getCashChangeFrom() > 0) {
                payNote += " (сдача с " + money(o->getCashChangeFrom()) + ")";
            }
        } else {
            payNote += " (УЖЕ ОПЛАЧЕНО)";
        }

        vector<string> lines = {
            "Статус: " + o->getStatus() + " | Время: " + o->getDeliveryTimeSlot() +
                " (~" + to_string(o->getEstimatedMinutes()) + " мин.)",
            "Клиент: " + clientInfo,
            "Адрес:  " + o->getDeliveryAddress(),
            "Оплата: " + payNote,
            "Приборы: " + to_string(o->getCutleryCount()) + " | Бесконтактно: " +
                string(o->isContactless() ? "ДА (оставить у двери)" : "Нет")
        };
        if (!o->getGiftItem().empty()) {
            lines.push_back("Подарок клиенту: " + o->getGiftItem());
        }
        if (!o->getComment().empty()) {
            lines.push_back("Комментарий: " + o->getComment());
        }
        printBox("ЗАКАЗ #" + to_string(o->getId()), lines, 11);
    }
}

void DeliverySystemApp::updateCourierDelivery(Courier& courier) {
    clearScreen();
    printBanner("ОБНОВЛЕНИЕ СТАТУСА ДОСТАВКИ");

    auto orders = ordersRepo.filter([&](const shared_ptr<Order>& order) {
        return order->getCourierId() == courier.getId() &&
               (order->getStatus() == "Назначен курьеру" || order->getStatus() == "В пути");
    });
    printOrders(orders);
    if (orders.empty()) {
        return;
    }

    int id = readInt("ID заказа (0 - отмена): ", 0, 1000000);
    if (id == 0) {
        return;
    }

    shared_ptr<Order> selected;
    for (const auto& o : orders) {
        if (o->getId() == id) {
            selected = o;
            break;
        }
    }
    if (!selected) {
        printError("Заказ с таким ID не найден среди ваших активных доставок.");
        return;
    }

    if (selected->getStatus() == "Назначен курьеру") {
        printMenuOption(1, "Забрал заказ с кухни -> статус \"В пути\"");
        printMenuOption(2, "Сразу подтвердить вручение -> статус \"Доставлен\"");
        printMenuOption(0, "Отмена");
        int action = readInt("Выберите действие: ", 0, 2);
        if (action == 1) {
            selected->setStatus("В пути");
            ordersRepo.saveToFile();
            writeReceipt(*selected);
            printSuccess("Статус обновлен: В пути.");
        } else if (action == 2) {
            courier.deliverOrder(*selected);
            awardOrderCashback(*selected);
            ordersRepo.saveToFile();
            usersRepo.saveToFile();
            writeReceipt(*selected);
            printSuccess("Заказ #" + to_string(id) + " доставлен! Клиенту начислен кэшбэк и обновлена карта.");
        }
    } else {
        if (readYesNo("Подтвердить, что заказ #" + to_string(id) + " вручен клиенту")) {
            courier.deliverOrder(*selected);
            awardOrderCashback(*selected);
            ordersRepo.saveToFile();
            usersRepo.saveToFile();
            writeReceipt(*selected);
            printSuccess("Доставка подтверждена! Клиенту начислен кэшбэк и обновлена карта.");
        }
    }
}

void DeliverySystemApp::showCourierStats(Courier& courier) const {
    clearScreen();
    printBanner("ИСТОРИЯ ДОСТАВОК И СТАТИСТИКА", courier.getFullName());

    auto completed = ordersRepo.filter([&](const shared_ptr<Order>& o) {
        return o->getCourierId() == courier.getId() && o->getStatus() == "Доставлен";
    });

    double totalTips = 0.0;
    double totalOrderSum = 0.0;
    for (const auto& o : completed) {
        totalTips += o->getCourierTip();
        totalOrderSum += o->calculateTotal();
    }

    printBox("СВОДКА КУРЬЕРА", {
        "Транспорт: " + courier.getVehicle() + " | Статус смены: " +
            string(courier.isOnShift() ? "На смене" : "Перерыв"),
        "Всего доставлено заказов: " + to_string(courier.getDeliveredCount()),
        "Общая стоимость доставленных заказов: " + money(totalOrderSum) + " руб.",
        "Заработано чаевых от клиентов: " + money(totalTips) + " руб.",
        "Средний рейтинг: " + formatRating(courier.getAverageRating(), courier.getRatingCount())
    }, 10);

    printOrders(completed);
}

void DeliverySystemApp::manageUsersMenu(Admin& admin) {
    bool working = true;
    while (working) {
        clearScreen();
        printBanner("УПРАВЛЕНИЕ ПОЛЬЗОВАТЕЛЯМИ");
        printMenuOption(1, "Список всех пользователей");
        printMenuOption(2, "Поиск и фильтрация пользователей");
        printMenuOption(3, "Добавить пользователя");
        printMenuOption(4, "Редактировать пользователя");
        printMenuOption(5, "Заблокировать / разблокировать");
        printMenuOption(6, "Удалить пользователя");
        printMenuOption(0, "Назад");

        int choice = readInt("Выберите действие: ", 0, 6);
        switch (choice) {
        case 1: showUsers(usersRepo.getAll()); pauseScreen(); break;
        case 2: searchAndFilterUsers(); pauseScreen(); break;
        case 3: addUser(); pauseScreen(); break;
        case 4: editUser(); break;
        case 5: toggleUserBlock(admin); pauseScreen(); break;
        case 6: deleteUser(admin); pauseScreen(); break;
        case 0: working = false; break;
        }
    }
}

string DeliverySystemApp::userDetail(shared_ptr<User> user) const {
    if (auto customer = dynamic_pointer_cast<Customer>(user)) {
        string cardStatus = customer->hasDiscountCard() ? "Карта -5%" : "Накопит.";
        return cardStatus + " | Бонусы: " + money(customer->getBonusPoints()) +
            " | Зак.: " + to_string(customer->getCompletedOrders());
    }
    if (auto courier = dynamic_pointer_cast<Courier>(user)) {
        return courier->getVehicle() + " | Дост.: " + to_string(courier->getDeliveredCount()) +
            " | " + (courier->isOnShift() ? "На смене" : "Перерыв");
    }
    if (auto admin = dynamic_pointer_cast<Admin>(user)) {
        return "Уровень доступа: " + to_string(admin->getAccessLevel());
    }
    return "-";
}

void DeliverySystemApp::showUsers(const vector<shared_ptr<User>>& users) const {
    if (users.empty()) {
        printInfo("Пользователи не найдены.");
        return;
    }

    vector<vector<string>> rows;
    for (const auto& user : users) {
        rows.push_back({
            to_string(user->getId()),
            user->getLogin(),
            user->getFullName(),
            user->getRole(),
            user->getActive() ? "Активен" : "Блок",
            userDetail(user)
        });
    }
    printTable(cout,
        {"ID", "Логин", "Имя", "Роль", "Статус", "Детали"},
        {4, 12, 18, 14, 8, 36},
        rows);
}

void DeliverySystemApp::searchAndFilterUsers() const {
    printMenuOption(1, "Поиск по логину, имени или телефону");
    printMenuOption(2, "Только клиенты");
    printMenuOption(3, "Только курьеры");
    printMenuOption(4, "Только администраторы");
    printMenuOption(0, "Отмена");

    int choice = readInt("Выберите фильтр: ", 0, 4);
    vector<shared_ptr<User>> result;
    if (choice == 1) {
        string q = readNonEmpty("Поисковый запрос: ");
        result = usersRepo.filter([&](const shared_ptr<User>& u) {
            return StringUtils::containsIgnoreCase(u->getLogin(), q) ||
                   StringUtils::containsIgnoreCase(u->getFullName(), q) ||
                   StringUtils::containsIgnoreCase(u->getPhone(), q);
        });
    } else if (choice == 2) {
        result = usersRepo.filter([](const shared_ptr<User>& u) { return u->getRole() == "Клиент"; });
    } else if (choice == 3) {
        result = usersRepo.filter([](const shared_ptr<User>& u) { return u->getRole() == "Курьер"; });
    } else if (choice == 4) {
        result = usersRepo.filter([](const shared_ptr<User>& u) { return u->getRole() == "Администратор"; });
    } else {
        return;
    }
    showUsers(result);
}

string DeliverySystemApp::readPassword() const {
    while (true) {
        string password = readMasked("Пароль (не менее 4 символов): ");
        if (utf8Length(password) >= 4 && StringUtils::isSafeText(password)) {
            return password;
        }
        printError("Пароль слишком короткий или содержит недопустимые символы.");
    }
}

string DeliverySystemApp::readLogin() const {
    while (true) {
        string login = readNonEmpty("Логин без пробелов: ");
        bool exists = usersRepo.findFirst([&](const shared_ptr<User>& u) {
            return u->getLogin() == login;
        }) != nullptr;

        if (login.find_first_of(" \t") != string::npos) {
            printError("Логин не должен содержать пробелы.");
        } else if (exists) {
            printError("Такой логин уже занят.");
        } else {
            return login;
        }
    }
}

string DeliverySystemApp::readDeliveryAddress(Customer& customer) {
    if (!customer.getAddress().empty()) {
        printInfo("Адрес в профиле: " + customer.getAddress());
    }

    while (true) {
        string address = readLine("Адрес доставки (Enter - взять из профиля): ");
        bool fromProfile = address.empty();
        if (fromProfile) {
            address = customer.getAddress();
        }

        if (address.empty()) {
            printError("Ошибка: введите адрес доставки");
        } else if (!StringUtils::isSafeText(address) || utf8Length(address) > 80) {
            printError("Ошибка: некорректный формат или длина адреса");
        } else if (!fromProfile && address != customer.getAddress() &&
                   readYesNo("Сохранить этот адрес в профиль")) {
            customer.setAddress(address);
            usersRepo.saveToFile();
            printSuccess("Адрес сохранен в профиле.");
            return address;
        } else {
            return address;
        }
    }
}

void DeliverySystemApp::addUser() {
    clearScreen();
    printBanner("ДОБАВЛЕНИЕ ПОЛЬЗОВАТЕЛЯ");
    printMenuOption(1, "Клиент");
    printMenuOption(2, "Курьер");
    printMenuOption(3, "Администратор");
    printMenuOption(0, "Отмена");

    int role = readInt("Роль: ", 0, 3);
    if (role == 0) {
        return;
    }

    string login = readLogin();
    string passwordHash = User::encryptPassword(readPassword());
    string fullName = readNonEmpty("Полное имя: ");
    string phone = readPhone("Телефон: ", true);
    int id = usersRepo.nextId();

    if (role == 1) {
        string addr = readOptional("Адрес: ", 80);
        usersRepo.add(make_shared<Customer>(id, login, passwordHash, addr, fullName, phone, true, 0.0, 0));
    } else if (role == 2) {
        printMenuOption(1, "Пешком");
        printMenuOption(2, "Велосипед");
        printMenuOption(3, "Самокат");
        printMenuOption(4, "Автомобиль");
        int vChoice = readInt("Транспорт курьера: ", 1, 4);
        string vehicles[] = {"Пешком", "Велосипед", "Самокат", "Автомобиль"};
        usersRepo.add(make_shared<Courier>(id, login, passwordHash, vehicles[vChoice - 1], fullName, phone));
    } else {
        int level = readInt("Уровень доступа (1-5): ", 1, 5);
        usersRepo.add(make_shared<Admin>(id, login, passwordHash, level, fullName, phone));
    }

    usersRepo.saveToFile();
    printSuccess("Пользователь добавлен с ID " + to_string(id));
}

void DeliverySystemApp::editUser() {
    clearScreen();
    printBanner("РЕДАКТИРОВАНИЕ ПОЛЬЗОВАТЕЛЯ");
    showUsers(usersRepo.getAll());

    int id = readInt("ID пользователя (0 - отмена): ", 0, 1000000);
    if (id == 0) {
        return;
    }

    shared_ptr<User> user = usersRepo.findById(id);
    if (!user) {
        printError("Пользователь не найден.");
        pauseScreen();
        return;
    }

    bool working = true;
    while (working) {
        clearScreen();
        printBanner("РЕДАКТИРОВАНИЕ: " + user->toString());
        printMenuOption(1, "Логин", user->getLogin());
        printMenuOption(2, "Пароль");
        printMenuOption(3, "Имя и телефон", user->getFullName() + " / " + user->getPhone());
        printMenuOption(4, "Ролевые параметры", userDetail(user));
        printMenuOption(0, "Назад");

        int choice = readInt("Что изменить: ", 0, 4);
        try {
            if (choice == 1) {
                string login = readNonEmpty("Новый логин без пробелов: ");
                bool exists = usersRepo.findFirst([&](const shared_ptr<User>& other) {
                    return other->getId() != id && other->getLogin() == login;
                }) != nullptr;
                if (exists) {
                    printError("Такой логин уже занят.");
                } else {
                    user->setLogin(login);
                }
            } else if (choice == 2) {
                user->setPassword(readPassword());
            } else if (choice == 3) {
                user->setFullName(readNonEmpty("Новое имя: "));
                user->setPhone(readPhone("Новый телефон: ", true));
            } else if (choice == 4) {
                if (auto customer = dynamic_pointer_cast<Customer>(user)) {
                    customer->setAddress(readOptional("Новый адрес: ", 80));
                    customer->setBonusPoints(readDouble("Бонусный баланс, руб.: ", 0, 10000));
                } else if (auto courier = dynamic_pointer_cast<Courier>(user)) {
                    courier->setVehicle(readNonEmpty("Новый транспорт: "));
                } else if (auto admin = dynamic_pointer_cast<Admin>(user)) {
                    admin->setAccessLevel(readInt("Новый уровень доступа (1-5): ", 1, 5));
                }
            } else {
                working = false;
            }

            if (working) {
                usersRepo.saveToFile();
                printSuccess("Изменения сохранены.");
                pauseScreen();
            }
        } catch (const AppException& error) {
            printError(error.what());
            pauseScreen();
        }
    }
}

void DeliverySystemApp::toggleUserBlock(Admin& admin) {
    clearScreen();
    printBanner("БЛОКИРОВКА / РАЗБЛОКИРОВКА ПОЛЬЗОВАТЕЛЯ");
    showUsers(usersRepo.getAll());

    int id = readInt("ID пользователя (0 - отмена): ", 0, 1000000);
    if (id == 0) {
        return;
    }
    if (id == admin.getId()) {
        printError("Нельзя заблокировать самого себя.");
        return;
    }

    shared_ptr<User> user = usersRepo.findById(id);
    if (!user) {
        printError("Пользователь не найден.");
        return;
    }

    user->setActive(!user->getActive());
    usersRepo.saveToFile();
    printSuccess(string("Статус пользователя ") + user->getLogin() + ": " +
        (user->getActive() ? "Активен" : "Заблокирован"));
}

void DeliverySystemApp::deleteUser(Admin& admin) {
    clearScreen();
    printBanner("УДАЛЕНИЕ ПОЛЬЗОВАТЕЛЯ");
    showUsers(usersRepo.getAll());

    int id = readInt("ID пользователя для удаления (0 - отмена): ", 0, 1000000);
    if (id == 0) {
        return;
    }
    if (id == admin.getId()) {
        printError("Нельзя удалить текущую учетную запись администратора.");
        return;
    }

    shared_ptr<User> user = usersRepo.findById(id);
    if (!user) {
        printError("Пользователь не найден.");
        return;
    }

    bool linked = ordersRepo.findFirst([id](const shared_ptr<Order>& order) {
        return order->getCustomerId() == id || order->getCourierId() == id;
    }) != nullptr;

    if (linked) {
        printError("Пользователь связан с существующими заказами. Используйте блокировку вместо удаления.");
        return;
    }

    if (readYesNo("Удалить пользователя " + user->getLogin())) {
        usersRepo.removeById(id);
        usersRepo.saveToFile();
        printSuccess("Пользователь удален.");
    }
}

void DeliverySystemApp::managePromosMenu() {
    bool working = true;
    while (working) {
        clearScreen();
        printBanner("УПРАВЛЕНИЕ ПРОМОКОДАМИ");
        showPromos(promosRepo.getAll());

        printMenuOption(1, "Добавить промокод");
        printMenuOption(2, "Включить / отключить промокод");
        printMenuOption(3, "Удалить промокод");
        printMenuOption(0, "Назад");

        int choice = readInt("Выберите действие: ", 0, 3);
        switch (choice) {
        case 1: addPromo(); pauseScreen(); break;
        case 2: togglePromo(); pauseScreen(); break;
        case 3: deletePromo(); pauseScreen(); break;
        case 0: working = false; break;
        }
    }
}

void DeliverySystemApp::showPromos(const vector<shared_ptr<PromoCode>>& promos) const {
    if (promos.empty()) {
        printInfo("Промокоды не найдены.");
        return;
    }

    vector<vector<string>> rows;
    for (const auto& p : promos) {
        rows.push_back({
            to_string(p->getId()),
            p->getCode(),
            to_string(p->getDiscountPercent()) + "%",
            money(p->getMinOrderAmount()) + " руб.",
            p->givesFreeDelivery() ? "Да" : "Нет",
            p->getActive() ? "Активен" : "Откл."
        });
    }
    printTable(cout, {"ID", "Код", "Скидка", "Мин. заказ", "Беспл. дост.", "Статус"},
        {4, 14, 8, 13, 13, 10}, rows);
}

void DeliverySystemApp::addPromo() {
    string code = readNonEmpty("Код промокода (латиница без пробелов, например SUMMER15): ", 20);
    int percent = readInt("Процент скидки (0-50): ", 0, 50);
    double minAmount = readDouble("Минимальная сумма заказа, руб.: ", 0, 10000);
    bool freeDel = readYesNo("Дает бесплатную доставку");

    try {
        int id = promosRepo.nextId();
        auto promo = make_shared<PromoCode>(id, code, percent, minAmount, freeDel, true);
        if (findPromoByCode(promo->getCode())) {
            printError("Промокод с таким кодом уже существует.");
            return;
        }
        promosRepo.add(promo);
        promosRepo.saveToFile();
        printSuccess("Промокод " + promo->getCode() + " добавлен.");
    } catch (const AppException& error) {
        printError(error.what());
    }
}

void DeliverySystemApp::togglePromo() {
    int id = readInt("ID промокода (0 - отмена): ", 0, 1000000);
    if (id == 0) return;

    shared_ptr<PromoCode> promo = promosRepo.findById(id);
    if (!promo) {
        printError("Промокод не найден.");
        return;
    }
    promo->setActive(!promo->getActive());
    promosRepo.saveToFile();
    printSuccess("Статус промокода обновлен.");
}

void DeliverySystemApp::deletePromo() {
    int id = readInt("ID промокода для удаления (0 - отмена): ", 0, 1000000);
    if (id == 0) return;

    if (promosRepo.removeById(id)) {
        promosRepo.saveToFile();
        printSuccess("Промокод удален.");
    } else {
        printError("Промокод с таким ID не найден.");
    }
}

void DeliverySystemApp::adminOrdersMenu() {
    bool working = true;
    while (working) {
        clearScreen();
        printBanner("УПРАВЛЕНИЕ ЗАКАЗАМИ И КУХНЕЙ");
        printOrders(ordersRepo.getAll());

        printMenuOption(1, "Поиск и фильтрация заказов");
        printMenuOption(2, "Сортировка заказов");
        printMenuOption(3, "Изменить статус заказа (кухня / отмена)");
        printMenuOption(4, "Назначить или сменить курьера");
        printMenuOption(5, "Посмотреть подробный чек заказа");
        printMenuOption(6, "Удалить отмененный заказ");
        printMenuOption(0, "Назад");

        int choice = readInt("Выберите действие: ", 0, 6);
        switch (choice) {
        case 1: filterAndSearchOrders(); pauseScreen(); break;
        case 2: sortOrders(); pauseScreen(); break;
        case 3: changeOrderStatus(); pauseScreen(); break;
        case 4: assignCourier(); pauseScreen(); break;
        case 5: {
            int id = readInt("ID заказа (0 - отмена): ", 0, 1000000);
            if (id > 0) {
                auto order = ordersRepo.findById(id);
                if (order) cout << '\n' << *order;
                else printError("Заказ не найден.");
                pauseScreen();
            }
            break;
        }
        case 6: deleteOrder(); pauseScreen(); break;
        case 0: working = false; break;
        }
    }
}

void DeliverySystemApp::printOrders(const vector<shared_ptr<Order>>& orders) const {
    if (orders.empty()) {
        printInfo("Заказы не найдены.");
        return;
    }

    vector<vector<string>> rows;
    for (const auto& order : orders) {
        string ratingStr = order->getCustomerRating() > 0
            ? (to_string(order->getCustomerRating()) + "/5")
            : "-";
        rows.push_back({
            to_string(order->getId()),
            userLogin(order->getCustomerId()),
            userLogin(order->getCourierId()),
            money(order->calculateTotal()),
            order->getPaymentType(),
            to_string(order->getEstimatedMinutes()) + "м",
            order->getStatus(),
            ratingStr
        });
    }
    printTable(cout,
        {"ID", "Клиент", "Курьер", "Сумма", "Оплата", "Срок", "Статус", "Оценка"},
        {4, 12, 12, 9, 10, 6, 17, 7},
        rows);
}

void DeliverySystemApp::filterAndSearchOrders() const {
    printMenuOption(1, "По статусу заказа");
    printMenuOption(2, "Поиск по логину клиента или адресу");
    printMenuOption(3, "Только заказы без курьера");
    printMenuOption(0, "Отмена");

    int choice = readInt("Фильтр: ", 0, 3);
    vector<shared_ptr<Order>> result;

    if (choice == 1) {
        vector<string> statuses = {
            "Подтвержден", "Готовится", "Готов к выдаче",
            "Назначен курьеру", "В пути", "Доставлен", "Отменен"
        };
        for (size_t i = 0; i < statuses.size(); ++i) {
            printMenuOption(static_cast<int>(i + 1), statuses[i]);
        }
        int s = readInt("Выберите статус: ", 1, static_cast<int>(statuses.size()));
        string target = statuses[s - 1];
        result = ordersRepo.filter([&](const shared_ptr<Order>& o) {
            return o->getStatus() == target;
        });
    } else if (choice == 2) {
        string q = readNonEmpty("Логин клиента или адрес: ");
        result = ordersRepo.filter([&](const shared_ptr<Order>& o) {
            return StringUtils::containsIgnoreCase(userLogin(o->getCustomerId()), q) ||
                   StringUtils::containsIgnoreCase(o->getDeliveryAddress(), q);
        });
    } else if (choice == 3) {
        result = ordersRepo.filter([](const shared_ptr<Order>& o) {
            return o->getCourierId() == 0 && o->getStatus() != "Отменен" && o->getStatus() != "Доставлен";
        });
    } else {
        return;
    }
    printOrders(result);
}

void DeliverySystemApp::sortOrders() {
    printMenuOption(1, "По номеру ID (возрастание)");
    printMenuOption(2, "По сумме заказа (дороже сверху)");
    printMenuOption(3, "По времени ожидания (меньше сверху)");
    printMenuOption(0, "Отмена");

    int choice = readInt("Сортировка: ", 0, 3);
    if (choice == 0) return;

    if (choice == 1) {
        ordersRepo.sort([](const shared_ptr<Order>& a, const shared_ptr<Order>& b) {
            return a->getId() < b->getId();
        });
    } else if (choice == 2) {
        ordersRepo.sort([](const shared_ptr<Order>& a, const shared_ptr<Order>& b) {
            return a->calculateTotal() > b->calculateTotal();
        });
    } else {
        ordersRepo.sort([](const shared_ptr<Order>& a, const shared_ptr<Order>& b) {
            return a->getEstimatedMinutes() < b->getEstimatedMinutes();
        });
    }
    printOrders(ordersRepo.getAll());
}

void DeliverySystemApp::changeOrderStatus() {
    int id = readInt("ID заказа для смены статуса (0 - отмена): ", 0, 1000000);
    if (id == 0) return;

    shared_ptr<Order> order = ordersRepo.findById(id);
    if (!order) {
        printError("Заказ не найден.");
        return;
    }

    printInfo("Текущий статус заказа #" + to_string(id) + ": " + order->getStatus());
    vector<string> statuses = {
        "Подтвержден", "Готовится", "Готов к выдаче",
        "Назначен курьеру", "В пути", "Доставлен", "Отменен"
    };
    for (size_t i = 0; i < statuses.size(); ++i) {
        printMenuOption(static_cast<int>(i + 1), statuses[i]);
    }
    int choice = readInt("Новый статус (0 - отмена): ", 0, static_cast<int>(statuses.size()));
    if (choice == 0) return;

    string oldStatus = order->getStatus();
    string newStatus = statuses[choice - 1];
    order->setStatus(newStatus);

    if (newStatus == "Доставлен" && oldStatus != "Доставлен") {
        order->setDeliveredAt(StringUtils::currentDateTime());
        if (order->getCourierId() > 0) {
            if (auto c = dynamic_pointer_cast<Courier>(usersRepo.findById(order->getCourierId()))) {
                c->incrementDelivered();
            }
        }
        awardOrderCashback(*order);
    } else if (newStatus == "Отменен" && oldStatus != "Отменен") {
        refundOrderBonuses(*order);
    }

    ordersRepo.saveToFile();
    usersRepo.saveToFile();
    writeReceipt(*order);
    printSuccess("Статус заказа обновлен на \"" + newStatus + "\".");
}

void DeliverySystemApp::assignCourier() {
    clearScreen();
    printBanner("НАЗНАЧЕНИЕ КУРЬЕРА");

    auto orders = ordersRepo.filter([](const shared_ptr<Order>& order) {
        return order->getStatus() != "Доставлен" && order->getStatus() != "Отменен";
    });
    printOrders(orders);
    if (orders.empty()) {
        return;
    }

    auto couriers = usersRepo.filter([](const shared_ptr<User>& user) {
        return dynamic_pointer_cast<Courier>(user) != nullptr && user->getActive();
    });
    if (couriers.empty()) {
        printError("В системе нет активных курьеров.");
        return;
    }
    showUsers(couriers);

    int orderId = readInt("ID заказа (0 - отмена): ", 0, 1000000);
    if (orderId == 0) return;

    shared_ptr<Order> selected = ordersRepo.findById(orderId);
    if (!selected || selected->getStatus() == "Доставлен" || selected->getStatus() == "Отменен") {
        printError("Этот заказ нельзя назначить курьеру.");
        return;
    }

    int courierId = readInt("ID курьера: ", 1, 1000000);
    auto courier = dynamic_pointer_cast<Courier>(usersRepo.findById(courierId));
    if (!courier || !courier->getActive()) {
        printError("Активный курьер с таким ID не найден.");
        return;
    }

    int cardPct = 0;
    if (auto c = dynamic_pointer_cast<Customer>(usersRepo.findById(selected->getCustomerId()))) {
        cardPct = c->getCardDiscountPercent();
    }

    selected->setCourierId(courierId);
    selected->setStatus("Назначен курьеру");
    selected->recalculateTotals(findPromoByCode(selected->getPromoCode()), courier->getVehicle(), cardPct);
    ordersRepo.saveToFile();
    writeReceipt(*selected);
    printSuccess("Курьер " + courier->getFullName() + " назначен на заказ #" + to_string(orderId));
}

void DeliverySystemApp::deleteOrder() {
    int id = readInt("ID отмененного заказа для удаления (0 - отмена): ", 0, 1000000);
    if (id == 0) return;

    shared_ptr<Order> order = ordersRepo.findById(id);
    if (!order) {
        printError("Заказ не найден.");
        return;
    }
    if (order->getStatus() != "Отменен") {
        printError("Удалять можно только заказы со статусом \"Отменен\".");
        return;
    }
    if (readYesNo("Удалить заказ #" + to_string(id) + " из истории")) {
        ordersRepo.removeById(id);
        ordersRepo.saveToFile();
        printSuccess("Заказ удален.");
    }
}

void DeliverySystemApp::makeSummaryReport() const {
    clearScreen();
    printBanner("СВОДНАЯ АНАЛИТИЧЕСКАЯ ОТЧЕТНОСТЬ");

    map<string, int> statusCount;
    map<string, double> revenueByCategory;
    map<string, int> dishPortions;

    double deliveredRevenue = 0.0;
    double totalDiscounts = 0.0;
    double totalTips = 0.0;
    int totalWaiting = 0;
    int deliveredCount = 0;
    int cancelledCount = 0;
    int orderCount = static_cast<int>(ordersRepo.getAll().size());

    for (const auto& order : ordersRepo.getAll()) {
        ++statusCount[order->getStatus()];
        totalWaiting += order->getEstimatedMinutes();

        if (order->getStatus() == "Доставлен") {
            ++deliveredCount;
            deliveredRevenue += order->calculateTotal();
            totalDiscounts += order->calculateDiscount() + order->getBonusUsed();
            totalTips += order->getCourierTip();

            for (size_t i = 0; i < order->getDishes().size(); ++i) {
                const auto& d = order->getDishes()[i];
                int q = order->getQuantities()[i];
                revenueByCategory[d->getCategory()] += d->getFinalPrice() * q;
                dishPortions[d->getName()] += q;
            }
        } else if (order->getStatus() == "Отменен") {
            ++cancelledCount;
        }
    }

    int customersCount = 0;
    int couriersCount = 0;
    int adminsCount = 0;
    for (const auto& u : usersRepo.getAll()) {
        if (u->getRole() == "Клиент") ++customersCount;
        else if (u->getRole() == "Курьер") ++couriersCount;
        else ++adminsCount;
    }

    int stopListCount = 0;
    for (const auto& d : dishesRepo.getAll()) {
        if (!d->getAvailability()) ++stopListCount;
    }

    double avgCheck = deliveredCount > 0 ? (deliveredRevenue / deliveredCount) : 0.0;
    double cancelRate = orderCount > 0 ? (100.0 * cancelledCount / orderCount) : 0.0;

    ostringstream report;
    report << "======================================================================\n"
           << "             СВОДНАЯ АНАЛИТИЧЕСКАЯ ОТЧЕТНОСТЬ СИСТЕМЫ\n"
           << "             Сформировано: " << StringUtils::currentDateTime() << "\n"
           << "======================================================================\n"
           << "Пользователи: всего " << usersRepo.getAll().size()
           << " (Клиенты: " << customersCount << ", Курьеры: " << couriersCount
           << ", Админы: " << adminsCount << ")\n"
           << "Меню блюд:    всего " << dishesRepo.getAll().size()
           << " (в стоп-листе: " << stopListCount << ")\n"
           << "Промокоды:    " << promosRepo.getAll().size() << "\n"
           << "Заказы:       всего " << orderCount
           << " (доля отмен: " << fixed << setprecision(1) << cancelRate << "%)\n\n"
           << "--- РАСПРЕДЕЛЕНИЕ ЗАКАЗОВ ПО СТАТУСАМ ---\n";

    for (const auto& item : statusCount) {
        report << "  * " << item.first << ": " << item.second << '\n';
    }

    report << "\n--- ФИНАНСОВЫЕ ПОКАЗАТЕЛИ (ПО ДОСТАВЛЕННЫМ ЗАКАЗАМ) ---\n"
           << "  * Выручка:              " << money(deliveredRevenue) << " руб.\n"
           << "  * Средний чек:          " << money(avgCheck) << " руб.\n"
           << "  * Скидки и бонусы:      " << money(totalDiscounts) << " руб.\n"
           << "  * Чаевые курьерам:      " << money(totalTips) << " руб.\n"
           << "  * Среднее время заказа: " << (orderCount > 0 ? totalWaiting / orderCount : 0) << " мин.\n";

    if (!revenueByCategory.empty()) {
        report << "\n--- ВЫРУЧКА ПО КАТЕГОРИЯМ БЛЮД ---\n";
        for (const auto& cat : revenueByCategory) {
            report << "  * " << cat.first << ": " << money(cat.second) << " руб.\n";
        }
    }

    if (!dishPortions.empty()) {
        vector<pair<string, int>> top(dishPortions.begin(), dishPortions.end());
        sort(top.begin(), top.end(),
            [](const pair<string, int>& a, const pair<string, int>& b) { return a.second > b.second; });
        report << "\n--- ТОП-5 БЛЮД ПО ПРОДАЖАМ ---\n";
        int limit = min(5, static_cast<int>(top.size()));
        for (int i = 0; i < limit; ++i) {
            report << "  " << (i + 1) << ". " << top[i].first << " - " << top[i].second << " порц.\n";
        }
    }

    report << "\n--- СТАТИСТИКА КУРЬЕРОВ ---\n";
    for (const auto& u : usersRepo.getAll()) {
        if (auto c = dynamic_pointer_cast<Courier>(u)) {
            report << "  * " << c->getFullName() << " (" << c->getVehicle() << "): "
                   << c->getDeliveredCount() << " дост., рейтинг "
                   << formatRating(c->getAverageRating(), c->getRatingCount()) << '\n';
        }
    }
    report << "======================================================================\n";

    ofstream out("data/summary_report.txt", ios::trunc);
    if (!out.is_open()) {
        throw FileException("Не удалось создать сводный отчет");
    }
    out << report.str();
    out.close();
    if (out.fail()) {
        throw FileException("Ошибка записи сводного отчета");
    }

    cout << report.str() << '\n';
    printSuccess("Аналитический отчет сохранен в data/summary_report.txt");
}

shared_ptr<PromoCode> DeliverySystemApp::findPromoByCode(const string& code) const {
    if (code.empty()) {
        return nullptr;
    }
    string upper = StringUtils::toUpperAscii(StringUtils::trim(code));
    return promosRepo.findFirst([&](const shared_ptr<PromoCode>& promo) {
        return promo->getCode() == upper;
    });
}

string DeliverySystemApp::userLogin(int id) const {
    if (id == 0) {
        return "-";
    }
    shared_ptr<User> user = usersRepo.findById(id);
    return user ? user->getLogin() : ("#" + to_string(id));
}

string DeliverySystemApp::userDisplayName(int id) const {
    if (id == 0) {
        return "-";
    }
    shared_ptr<User> user = usersRepo.findById(id);
    return user ? user->getFullName() : ("Пользователь #" + to_string(id));
}

string DeliverySystemApp::userPhone(int id) const {
    if (id == 0) {
        return "-";
    }
    shared_ptr<User> user = usersRepo.findById(id);
    return (user && !user->getPhone().empty()) ? user->getPhone() : "не указан";
}

void DeliverySystemApp::refundOrderBonuses(const Order& order) {
    if (order.getBonusUsed() <= 0) {
        return;
    }
    auto customer = dynamic_pointer_cast<Customer>(usersRepo.findById(order.getCustomerId()));
    if (customer) {
        customer->addBonuses(order.getBonusUsed());
    }
}

void DeliverySystemApp::awardOrderCashback(const Order& order) {
    auto customer = dynamic_pointer_cast<Customer>(usersRepo.findById(order.getCustomerId()));
    if (!customer) {
        return;
    }
    double base = max(0.0, order.calculateSubtotal() - order.calculateDiscount());
    double cashback = base * (Customer::cashbackPercent / 100.0);
    if (cashback > 0.01) {
        customer->addBonuses(cashback);
    }
    customer->incrementCompletedOrders();
}

}
