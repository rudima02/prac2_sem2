import java.util.Scanner;

public class Main {

    enum Task {
        Exit,
        ExpMod,
        EuclidMod,
        ModInverse,
        Shamir,
        ChainFraction,
        ChainFractionMenu,
        ShamirMITM
    }

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        while (true) {
            System.out.println("Выберите номер задания:\n" +
                    "1 - a^x mod p\n" +
                    "2 - Расширенный алгоритм Евклида\n" +
                    "3 - Нахождение обратного числа\n" +
                    "4 - Шифр Шамира\n" +
                    "5 - Уравнение\n" +
                    "6 - Цепная дробь\n" +
                    "7 - Атака на алгоритм Шамира\n" +
                    "0 - Выход\n> ");

            int input = sc.nextInt();

            Task choice;
            try {
                choice = Task.values()[input];
            } catch (Exception e) {
                System.out.println("Неверный выбор");
                continue;
            }

            switch (choice) {
                case Exit -> { return; }
                case ExpMod -> Menu.expModMenu();
                case EuclidMod -> Menu.euclidModMenu();
                case ModInverse -> Menu.modInverseMenu();
                case Shamir -> Menu.cryptShamir();
                case ChainFraction -> Menu.solveDiophantineMenu();
                case ChainFractionMenu -> Menu.chainFractionMenu();
                case ShamirMITM -> Menu.mitmMenu();
            }
        }
    }
}
