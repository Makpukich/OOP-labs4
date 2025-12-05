#include <iostream>
#include <memory>

#include "include/array.hpp"
#include "include/pentagon.hpp"
#include "include/hexagon.hpp"
#include "include/octagon.hpp"

int main() {
    try {
        std::cout << "=== Testing Figures ===\n\n";

        // Создание фигур
        auto pentagon = std::make_shared<Pentagon<int>>(
            Pentagon<int>({
                Point<int>{0, 0},
                Point<int>{2, 0},
                Point<int>{3, 2},
                Point<int>{1, 4},
                Point<int>{-1, 2}
            })
        );
        
        std::cout << "Pentagon created: ";
        pentagon->print(std::cout);
        std::cout << "\nCenter: " << pentagon->getCenter();
        std::cout << "\nArea: " << static_cast<double>(*pentagon) << "\n\n";

        auto hexagon = std::make_shared<Hexagon<double>>(
            Hexagon<double>({
                Point<double>{0.0, 0.0},
                Point<double>{2.0, 0.0},
                Point<double>{3.0, 1.0},
                Point<double>{2.0, 2.0},
                Point<double>{0.0, 2.0},
                Point<double>{-1.0, 1.0}
            })
        );
        
        std::cout << "Hexagon created: ";
        hexagon->print(std::cout);
        std::cout << "\nCenter: " << hexagon->getCenter();
        std::cout << "\nArea: " << static_cast<double>(*hexagon) << "\n\n";

        auto octagon = std::make_shared<Octagon<float>>(
            Octagon<float>({
                Point<float>{0, 0},
                Point<float>{2, 0},
                Point<float>{3, 1},
                Point<float>{3, 3},
                Point<float>{2, 4},
                Point<float>{0, 4},
                Point<float>{-1, 3},
                Point<float>{-1, 1}
            })
        );
        
        std::cout << "Octagon created: ";
        octagon->print(std::cout);
        std::cout << "\nCenter: " << octagon->getCenter();
        std::cout << "\nArea: " << static_cast<double>(*octagon) << "\n\n";

        std::cout << "=== Testing Array ===\n\n";
        
        Array<int> array_int(2);
        
        auto pentagon2 = std::make_shared<Pentagon<int>>(
            Pentagon<int>({
                Point<int>{1, 1},
                Point<int>{3, 1},
                Point<int>{4, 3},
                Point<int>{2, 5},
                Point<int>{0, 3}
            })
        );

        array_int.addFigure(pentagon);
        array_int.addFigure(pentagon2);
        
        std::cout << "Array size: " << array_int.getSize() << "\n";
        std::cout << "Array capacity: " << array_int.getCapacity() << "\n";
        
        std::cout << "\nFigures in array:\n";
        array_int.printFigures();
        
        std::cout << "\nTotal area: " << array_int.getAllArea() << "\n\n";

        std::cout << "Testing operator[]:\n";
        auto figure = array_int[0];
        if (figure) {
            std::cout << "Figure at index 0: ";
            figure->print(std::cout);
            std::cout << "\n";
        }

        std::cout << "\nTesting removeFigure:\n";
        std::cout << "Before removal - size: " << array_int.getSize() << "\n";
        array_int.removeFigure(0);
        std::cout << "After removal - size: " << array_int.getSize() << "\n";
        
        std::cout << "\nRemaining figures:\n";
        array_int.printFigures();
        
        std::cout << "\n=== Testing with different types ===\n\n";
        
        Array<double> array_double;
        array_double.addFigure(hexagon);
        
        auto hexagon2 = std::make_shared<Hexagon<double>>(
            Hexagon<double>({
                Point<double>{1.0, 1.0},
                Point<double>{3.0, 1.0},
                Point<double>{4.0, 2.0},
                Point<double>{3.0, 3.0},
                Point<double>{1.0, 3.0},
                Point<double>{0.0, 2.0}
            })
        );
        array_double.addFigure(hexagon2);
        
        std::cout << "Double array total area: " << array_double.getAllArea() << "\n";
        
        std::cout << "\n=== Testing copy and move ===\n\n";
        
        Array<int> array_copy = array_int; 
        std::cout << "Copy size: " << array_copy.getSize() << "\n";
        
        Array<int> array_move = std::move(array_int); 
        std::cout << "After move - original size: " << array_int.getSize() << "\n";
        std::cout << "After move - new array size: " << array_move.getSize() << "\n";

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}