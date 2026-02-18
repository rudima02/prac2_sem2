#include <iostream>
#include <limits>
#include "menu.h"
#include "mathUtils.h"

enum class Task : int {
    Exit = 0,
    ExpMod = 1,
    EuclidMod = 2,
    ModInverse = 3,
    Shamir = 4,
    ChainFraction = 5,
    chainFractionMenu = 6,
    ShamirMITM = 7

};

int main() {
    while (true) {
        std::cout << "Выберите номер задания:\n"
                  << "1 - a^x mod p\n"
                  << "2 - Расширенный алгоритм Евклида\n"
                  << "3 - Нахождение обратного числа\n"
                  << "4 - Шифр Шамира\n"
                  << "5 - Уравнение\n"
                  << "6 - Цепная дробь\n"
                  << "7 - Атака на алгоритм Шамира\n"
                  << "0 - Выход\n> ";

        int input;
        std::cin >> input;

        Task choice = static_cast<Task>(input);

        switch (choice) {
            case Task::Exit: return 0;
            case Task::ExpMod: expModMenu(); break;
            case Task::EuclidMod: euclidModMenu(); break;
            case Task::ModInverse: modInverseMenu(); break;
            case Task::Shamir: cryptShamir(); break;
            case Task::ChainFraction: solveDiophantineMenu(); break;
            case Task::chainFractionMenu: chainFractionMenu(); break;
            case Task::ShamirMITM: mitmMenu(); break;
            default:
                std::cout << "Неверный выбор\n";
                break;
        }
    }
}
