#include "interface.h"
#include <cstdlib>
#include <ctime>

int main() {
    // Один раз задаём начальное значение генератора случайных ходов.
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    Application application;
    return application.run();
}
