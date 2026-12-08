#include "io/obj_reader.hpp"

#include <sstream>
#include <stdexcept>
#include <string>

std::vector<std::array<Vector, 3>> readObj(std::istream& in) {
    std::vector<Vector> corners;
    std::vector<std::array<Vector, 3>> triangles;

    std::string line;
    while (std::getline(in, line)) {
        std::istringstream words(line);
        std::string kind;
        words >> kind;

        if (kind == "v") {
            double x, y, z;
            words >> x >> y >> z;
            corners.push_back(Vector(x, y, z));
        } else if (kind == "f") {
            std::vector<Vector> face;
            std::string word;
            while (words >> word) {
                // "7/3/1": stoi reads the corner number, 7, and stops at the slash. Numbers start at 1.
                int number = std::stoi(word);
                if (number < 1 || number > static_cast<int>(corners.size())) {
                    throw std::runtime_error("OBJ face uses a missing corner: " + line);
                }
                face.push_back(corners[number - 1]);
            }

            if (face.size() != 3 && face.size() != 4) {
                throw std::runtime_error("OBJ face must have 3 or 4 corners: " + line);
            }
            triangles.push_back({face[0], face[1], face[2]});
            if (face.size() == 4) {
                triangles.push_back({face[0], face[2], face[3]});
            }
        }
    }
    return triangles;
}
