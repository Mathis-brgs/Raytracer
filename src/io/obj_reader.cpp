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
                // "7/3/1": stoi reads the corner number, 7, and stops at the slash.
                int number = std::stoi(word);
                // From 1 counting up, or from the last corner read counting back: an index into corners.
                int index = number > 0 ? number - 1 : static_cast<int>(corners.size()) + number;
                if (number == 0 || index < 0 || index >= static_cast<int>(corners.size())) {
                    throw std::runtime_error("OBJ face uses a missing corner: " + line);
                }
                face.push_back(corners[index]);
            }

            if (face.size() < 3) {
                throw std::runtime_error("OBJ face must have at least 3 corners: " + line);
            }
            // A fan from the first corner.
            for (size_t i = 1; i + 1 < face.size(); i++) {
                triangles.push_back({face[0], face[i], face[i + 1]});
            }
        }
    }
    return triangles;
}
