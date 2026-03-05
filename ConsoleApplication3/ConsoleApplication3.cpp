#include <iostream>
#include <map>
#include <ctime>
#include <vector>
using namespace std;

enum class ErrorCode {
    SUCCESS,
    FILE_NOT_FOUND,
    ACCESS_DENIED,
    OUT_OF_MEMORY
};

ErrorCode check_error_condition(bool file_exists, bool has_access, bool memory_available) {
    if (!file_exists) return ErrorCode::FILE_NOT_FOUND;
    if (!has_access) return ErrorCode::ACCESS_DENIED;
    if (!memory_available) return ErrorCode::OUT_OF_MEMORY;
    return ErrorCode::SUCCESS;
}

string error_code_to_string(ErrorCode code) {
    switch (code) {
    case ErrorCode::SUCCESS:       return "Успешно";
    case ErrorCode::FILE_NOT_FOUND:return "Файл не найден";
    case ErrorCode::ACCESS_DENIED: return "Отказано в доступе";
    case ErrorCode::OUT_OF_MEMORY: return "Недостаточно памяти";
    default:                      return "Неизвестная ошибка";
    }
}

// ★ Задача №2: управление днями недели
enum class Day {
    MONDAY, TUESDAY, WEDNESDAY, THURSDAY, FRIDAY, SATURDAY, SUNDAY
};

const char* day_name(Day day) {
    static const std::map<Day, const char*> names = {
        {Day::MONDAY,     "Понедельник"},
        {Day::TUESDAY,    "Вторник"},
        {Day::WEDNESDAY,  "Среда"},
        {Day::THURSDAY,   "Четверг"},
        {Day::FRIDAY,     "Пятница"},
        {Day::SATURDAY,   "Суббота"},
        {Day::SUNDAY,     "Воскресенье"}
    };
    return names.at(day);
}

bool is_weekend(Day day) {
    return day == Day::SATURDAY || day == Day::SUNDAY;
}

// ★ Задача №3: конечный автомат светофора
enum class TrafficLight {
    RED, GREEN, YELLOW
};

TrafficLight next_state(TrafficLight current) {
    switch (current) {
    case TrafficLight::RED:      return TrafficLight::GREEN;
    case TrafficLight::GREEN:    return TrafficLight::YELLOW;
    case TrafficLight::YELLOW:   return TrafficLight::RED;
    default:                     return TrafficLight::RED;
    }
}


enum DisplayFlags : unsigned int {
    BORDER = 1 << 0, // 0001
    GRID = 1 << 1, // 0010
    AXIS = 1 << 2, // 0100
    LEGEND = 1 << 3  // 1000
};

void display_options(unsigned int flags) {
    cout << "Активированные опции:\n";
    if (flags & BORDER) std::cout << "- Граница\n";
    if (flags & GRID)   std::cout << "- Сетка\n";
    if (flags & AXIS)   std::cout << "- Оси координат\n";
    if (flags & LEGEND) std::cout << "- Легенда\n";
}


enum class LogLevel {
    DEBUG, INFO, WARNING, ERROR
};

void log_message(LogLevel level, const std::string& message) {
    time_t now = time(nullptr);
    tm* local_time = localtime(&now);
    std::cout << "[" << asctime(local_time) << "] ";
    switch (level) {
    case LogLevel::DEBUG: cout << "DEBUG"; break;
    case LogLevel::INFO:  cout << "INFO "; break;
    case LogLevel::WARNING: cout << "WARN "; break;
    case LogLevel::ERROR: cout << "ERROR"; break;
    }
    cout << ": " << message << "\n";
}


int main() {

    auto err_result = check_error_condition(false, true, true);
    cout << error_code_to_string(err_result) << std::endl;

    // Проверка дней недели
    for (int i = 0; i <= 6; ++i) {
        Day d = static_cast<Day>(i);
        cout << day_name(d) << ": ";
        if (is_weekend(d)) {
            cout << "Выходной\n";
        }
        else {
            cout << "Рабочий день\n";
        }
    }


    TrafficLight light = TrafficLight::RED;
    cout << "Начальное состояние: Красный" << std::endl;
    for (int i = 0; i < 5; ++i) {
        light = next_state(light);
        switch (light) {
        case TrafficLight::RED:
            cout << "Красный" << std::endl; break;
        case TrafficLight::GREEN:
            cout << "Зелёный" << std::endl; break;
        case TrafficLight::YELLOW:
            cout << "Жёлтый" << std::endl; break;
        }
    }


    unsigned int options = BORDER | AXIS | LEGEND;
    display_options(options);


    log_message(LogLevel::INFO, "Приложение запущено успешно.");
    log_message(LogLevel::WARNING, "Запас оперативной памяти низкий.");
    log_message(LogLevel::ERROR, "Возникла критическая ошибка ввода-вывода.");

    return 0;
}