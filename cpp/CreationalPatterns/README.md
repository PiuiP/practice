## Порождающие паттерны (GoF, всего 5, но на практике тут рассмотрели ток 3)

Все решают одну задачу: отделить создание объекта от его использования,
чтобы `new КонкретныйКласс()` не был размазан по всему коду.

Полная пятёрка: Abstract Factory, Factory Method, Builder, Singleton, Prototype.
В лабе только первые три, остальные для общего понимания.

### 1. Abstract Factory — первое, второе, компот

Создаёт **семейство** связанных объектов. Интерфейс фиксирует **состав комплекта**,
конкретная фабрика определяет **наполнение**.

Комплексный обед: `ILunchFactory` объявляет, что обязано быть первое + второе + компот.
- школьная столовая → борщ + пюре + компот
- кафе → окрошка + греча + квас

Студент (клиент) говорит «дай комплексный обед» и не выбирает блюда поштучно,
по сути ему все равно что там будет, главное наполнение соответствовало тому, за что он заплатил.

**Две гарантии, и они разные:**
1. *Полнота* - от компилятора. Не переопределил все чисто виртуальные методы →
   класс остался абстрактным → объект не создать. «Обед без компота» просто не соберётся.
2. *Согласованность* — от архитектуры, не от компилятора. Компилятор не проверит,
   что EnglishFactory (отсылОчка на файл в текущей директории, кусок кода см. ниже) не подсунет русские субтитры.
   Но клиент берёт всё из **одной** фабрики и не собирает комплект поштучно — рассинхрон невозможен конструктивно.


*Обязательно ли продукты — интерфейсы? Можно просто строки?*
Технически можно, работать будет. Но тогда это уже не Abstract Factory:
паттерн про создание **объектов с поведением**, а не про возврат значений.
Если возвращать `EnglishAudio*` — клиент намертво привязан к конкретному классу,
привет нарушение DIP и OCP. Поэтому конкретная фабрика создаёт `EnglishAudio`,
но отдаёт его «упакованным» в `IAudioTrack*`. Смысл упаковки:
- DIP: клиент зависит от абстракции
- полиморфизм: в `IAudioTrack*` влезет любой наследник

Если продукт — просто строка/число/флаг, паттерн избыточен, хватит enum.

*Где собственно «абстрактная фабрика»?*
Это **базовый интерфейс** (`IMediaFactory`), а не реализации.
`EnglishFactory` / `RussianFactory` — конкретные фабрики.
Называется так потому, что клиент работает только с абстрактной фабрикой.

*Паттерн физически защищает от обхода?*
Нет. Это архитектурное соглашение. Если сделаю поля public или напишу
`setAudio(IAudioTrack*)` — сама себе сломаю согласованность, и никто не запретит.
Держится на инкапсуляции: поля private, отдельных сеттеров нет,
есть только `setLanguage(factory)`, который меняет оба продукта сразу.

В C++ интерфейс = абстрактный класс, у которого все методы чисто виртуальные (`= 0`).
Это не две разные сущности. Интерфейс объявляет слоты, наследники их реализуют. Кто бы мог подумать, вау.

**Пример из этой же директории**

```cpp
// ABSTRACT FACTORY: кинопрокат (звук + субтитры)

// Абстрактные продукты
class IAudioTrack {
public:
    virtual ~IAudioTrack() = default;
    virtual std::string language() const = 0;
};
class ISubtitles {
public:
    virtual ~ISubtitles() = default;
    virtual std::string language() const = 0;
};

// Конкретные продукты
class EnglishAudio     : public IAudioTrack { public: std::string language() const override { return "English"; } };
class RussianAudio     : public IAudioTrack { public: std::string language() const override { return "Russian"; } };
class EnglishSubtitles : public ISubtitles  { public: std::string language() const override { return "English"; } };
class RussianSubtitles : public ISubtitles  { public: std::string language() const override { return "Russian"; } };

// Абстрактная фабрика — создаёт согласованное семейство продуктов
class IMediaFactory {
public:
    virtual ~IMediaFactory() = default;
    virtual IAudioTrack* createAudio() = 0;
    virtual ISubtitles*  createSubtitles() = 0;
};
class EnglishFactory : public IMediaFactory {
public:
    IAudioTrack* createAudio()     override { return new EnglishAudio(); }
    ISubtitles*  createSubtitles() override { return new EnglishSubtitles(); }
};
class RussianFactory : public IMediaFactory {
public:
    IAudioTrack* createAudio()     override { return new RussianAudio(); }
    ISubtitles*  createSubtitles() override { return new RussianSubtitles(); }
};

// Клиент паттерна Abstract Factory
class RentalOrder {
    std::string film;
    IAudioTrack* audio;
    ISubtitles*  subtitles;
public:
    RentalOrder(const std::string& filmTitle, IMediaFactory& factory)
        : film(filmTitle), audio(nullptr), subtitles(nullptr) {
        setLanguage(factory);
    }
    ~RentalOrder() { delete audio; delete subtitles; }

    // копировать заказ нельзя: две копии удалили бы одни и те же объекты дважды
    RentalOrder(const RentalOrder&) = delete;
    RentalOrder& operator=(const RentalOrder&) = delete;

    // смена языка: звуковая дорожка и субтитры меняются вместе
    void setLanguage(IMediaFactory& factory) {
        delete audio; delete subtitles;
        audio = factory.createAudio();
        subtitles = factory.createSubtitles();
    }
    std::string audioLanguage() const { return audio->language(); }
    std::string subtitlesLanguage() const { return subtitles->language(); }
    void print() const {
        std::cout << "Film: " << film << " | audio: " << audioLanguage()
                  << " | subtitles: " << subtitlesLanguage() << "\n";
    }
};
```

### 2. Factory Method — один слот, наследник решает

Продолжаю столовую: слот теперь **один** — «напиток».
Базовый класс обязан выдать напиток, а какой — решает наследник:
чайная → чай, кофейня → кофе, столовая → компот.

Главное отличие от предыдущего: тут работает **наследование**, а не композиция.
Я не передаю объект-фабрику в конструктор, я наследуюсь и переопределяю метод.

Прикол: в базовом классе есть **готовая бизнес-логика**,
которая вызывает абстрактный метод создания. То есть
типа «я знаю, что делать с продуктом, но не знаю, какой он будет».

```cpp
class IPiece {                                  // Product
public:
    virtual ~IPiece() = default;
    virtual int cellCount() const = 0;
};
class NormalPiece : public IPiece { public: int cellCount() const override { return 4; } };
class SuperPiece  : public IPiece { public: int cellCount() const override { return 8; } };

class Game {                                    // Creator
public:
    virtual ~Game() = default;
    virtual IPiece* createPiece() = 0;          // фабричный метод

    void spawn() {                              // бизнес-логика в базовом классе
        IPiece* p = createPiece();
        std::cout << "Spawned: " << p->cellCount() << " cells\n";
        delete p;
    }
};

class NormalGame : public Game {
public:
    IPiece* createPiece() override { return new NormalPiece(); }
};
class SuperGame : public Game {
public:
    IPiece* createPiece() override { return new SuperPiece(); }
};
```


| | Abstract Factory | Factory Method |
|---|---|---|
| сколько продуктов | семейство | один |
| механизм | композиция (передаю фабрику) | наследование (override) |
| кто решает | конкретная фабрика | конкретный подкласс |

Бонус: AF часто реализуется **через набор фабричных методов**.
`createAudio()` и `createSubtitles()` в моём `IMediaFactory` — они и есть фабричные методы,
просто сгруппированные в один объект.

### 3. Builder — один процесс, разные представления

Сложный объект собирается **по шагам**. Director знает порядок, Builder знает, как
отрисовать каждый шаг, Product — результат.

Под пример из моей реализации: процесс разбора статьи всегда одинаковый —
заголовок → авторы → текст → проверка хеша → оформить.
А во что оформить, решает строитель: XMLBuilder, HTMLBuilder, MarkdownBuilder или ебануть презентацию.

```cpp
class Document { public: std::string content; };

class IArticleBuilder {
public:
    virtual ~IArticleBuilder() = default;
    virtual void buildTitle(const std::string&) = 0;
    virtual void buildAuthors(const std::string&) = 0;
    virtual void buildBody(const std::string&) = 0;
    virtual Document getResult() = 0;
};

class XMLBuilder : public IArticleBuilder {
    Document doc;
public:
    void buildTitle(const std::string& t) override { doc.content += "<title>" + t + "</title>\n"; }
    void buildAuthors(const std::string& a) override { doc.content += "<authors>" + a + "</authors>\n"; }
    void buildBody(const std::string& b) override { doc.content += "<body>" + b + "</body>\n"; }
    Document getResult() override { return doc; }
};

class Director {
    IArticleBuilder& builder;
public:
    Director(IArticleBuilder& b) : builder(b) {}
    void construct(const Article& src) {
        builder.buildTitle(src.title);
        builder.buildAuthors(src.authors);
        builder.buildBody(src.body);
    }
};
```

Для лабы: проверку хеша делаю **до** начала сборки, в Director.
Не сошёлся — сборку вообще не начинаем. Валидация в одном месте, а не в каждом строителе.

Builder ≠ AF: Builder собирает **один** сложный объект пошагово и отдаёт в конце через
`getResult()`. AF выдаёт готовое семейство сразу.

### 4. Singleton

Ровно один экземпляр на всю программу + глобальная точка доступа.

```cpp
class Logger {
public:
    static Logger& getInstance() {
        static Logger instance;   // создаётся при первом вызове, thread-safe с C++11
        return instance;
    }
    void log(const std::string& msg) { /* ... */ }
private:
    Logger() = default;
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
};
```

Это Meyers' Singleton, самый нормальный вариант на C++.

**Единственный паттерн из пятёрки, который защищён физически:**

```cpp
Logger a;                        // ошибка: конструктор приватный
Logger b = Logger::getInstance();// ошибка: копирование удалено
```

Остальные четыре — соглашения, а тут реальный запрет от компилятора.

Где реально нужен: логгер, конфиг, пул соединений.

**Почему его ругают:** нарушает SRP (класс управляет и логикой, и своей единственностью),
нарушает DIP (`getInstance()` — жёсткая привязка к конкретному классу),
глобальное состояние тяжело тестировать. Многие считают антипаттерном. Пусть поплачут.

### 5. Prototype

Новый объект = клон существующего, а не создание с нуля.
Не заполняю 40 полей заново — копирую готовый бланк и правлю пару строк.
Нужно, когда создание через конструктор дорогое (запрос в БД, чтение файла, тяжёлые данные).

```cpp
class IPrototype {
public:
    virtual ~IPrototype() = default;
    virtual std::unique_ptr<IPrototype> clone() const = 0;   // "виртуальный конструктор"
};

class Patient : public IPrototype {
    std::string name;
    std::vector<std::shared_ptr<IPrescription>> prescriptions;
public:
    Patient(std::string n) : name(std::move(n)) {}
    std::unique_ptr<IPrototype> clone() const override {
        return std::make_unique<Patient>(*this);
    }
};
```

**clone() vs конструктор копирования:**
конструктор копирования статический, тип надо знать при компиляции.
`clone()` виртуальный — работает через указатель на базу, тип знать не нужно.

**Чутка костыль из примеры:**
у `Patient` лежит `vector<shared_ptr<IPrescription>>`. При обычном копировании
скопируется вектор, но **сами назначения — нет**. Оба пациента будут ссылаться
на одни и те же объекты. Это shallow copy.
Если нужны независимые назначения — надо клонировать и их (deep copy). Но тут можно, я разрешаю.

---