#ifndef CUBE_H
#define CUBE_H

#include <iostream>
#include <string>
#include <unistd.h>


bool isTTY() {
    return isatty(fileno(stdout));
}


class Cube {
private:
    // Enum representing the six cube faces using standard orientation
    enum Face { UP, DOWN, FRONT, BACK, RIGHT, LEFT };

    // Struct to represent an edge reference on a face
    struct FaceEdge {
        Face face;   // Which face
        int index;   // Row or column index (0-2)
    };

    // 6 faces, each with a 3x3 grid of color chars
    char faces[6][3][3];

    // Standard color assigned to each face index
    const char colors[6] = { 'W', 'Y', 'G', 'B', 'R', 'O' };

    // Resets all 6 faces to their base colors
    void reset() {
        for (int f = 0; f < 6; f++) {
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    faces[f][i][j] = colors[f];
                }
            }
        }
    }

    std::string getColoredChar(char c, bool color = false) {
        if (!color) {
            return std::string(1, c);   // just return the raw character
        }

        // colored output
        std::string bold = "\033[1m", reset = "\033[0m";
        switch (c) {
        case 'W': return bold + "\033[37mW" + reset;
        case 'Y': return bold + "\033[33mY" + reset;
        case 'R': return bold + "\033[31mR" + reset;
        case 'O': return bold + "\033[35mO" + reset;
        case 'G': return bold + "\033[32mG" + reset;
        case 'B': return bold + "\033[34mB" + reset;
        default:  return std::string(1, c);
        }
    }

    // Rotate the face 90 degrees clockwise
    void rotateFaceClockwise(int face) {
        char temp[3][3];
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                temp[j][2 - i] = faces[face][i][j];
            }
        }
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                faces[face][i][j] = temp[i][j];
            }
        }
    }

    // Rotate the face 90 degrees counter-clockwise
    void rotateFaceCounterClockwise(int face) {
        char temp[3][3];
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                temp[2 - j][i] = faces[face][i][j];
            }
        }
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                faces[face][i][j] = temp[i][j];
            }
        }
    }

    // Rotate row/column edges among 4 adjacent faces
    void rotateSideStickers(FaceEdge edges[4], char edgeType) {
        char temp[3];
        for (int i = 0; i < 3; i++) {
            temp[i] = (edgeType == 'r') ? faces[edges[3].face][edges[3].index][i]
                : faces[edges[3].face][i][edges[3].index];
        }
        for (int k = 3; k > 0; k--) {
            for (int i = 0; i < 3; i++) {
                if (edgeType == 'r') {
                    faces[edges[k].face][edges[k].index][i] = faces[edges[k - 1].face][edges[k - 1].index][i];
                }
                else {
                    faces[edges[k].face][i][edges[k].index] = faces[edges[k - 1].face][i][edges[k - 1].index];
                }
            }
        }
        for (int i = 0; i < 3; i++) {
            if (edgeType == 'r') {
                faces[edges[0].face][edges[0].index][i] = temp[i];
            }
            else {
                faces[edges[0].face][i][edges[0].index] = temp[i];
            }
        }
    }

    // Like rotateSideStickers, but supports reversing sticker order on any face
    void rotateReversedEdges(FaceEdge edges[4], char type, bool reverse[4]) {
        char temp[3];

        // Step 1: Copy last face's edge into temp
        for (int i = 0; i < 3; i++) {
            int src = reverse[3] ? 2 - i : i;
            temp[i] = (type == 'r') ? faces[edges[3].face][edges[3].index][src]
                : faces[edges[3].face][src][edges[3].index];
        }

        // Step 2: Rotate others
        for (int k = 3; k > 0; k--) {
            for (int i = 0; i < 3; i++) {
                int dstIdx = reverse[k] ? 2 - i : i;
                int srcIdx = reverse[k - 1] ? 2 - i : i;
                if (type == 'r') {
                    faces[edges[k].face][edges[k].index][dstIdx] = faces[edges[k - 1].face][edges[k - 1].index][srcIdx];
                }
                else {
                    faces[edges[k].face][dstIdx][edges[k].index] = faces[edges[k - 1].face][srcIdx][edges[k - 1].index];
                }
            }
        }

        // Step 3: Put temp into the first face
        for (int i = 0; i < 3; i++) {
            int dst = reverse[0] ? 2 - i : i;
            if (type == 'r') {
                faces[edges[0].face][edges[0].index][dst] = temp[i];
            }
            else {
                faces[edges[0].face][dst][edges[0].index] = temp[i];
            }
        }
    }

public:
    // Constructor initializes the cube in a solved state
    Cube() {
        reset();
    }

    // U: Rotate UP face and top edge rows of side faces
    void moveU() {
        rotateFaceClockwise(UP);
        FaceEdge edges[4] = { {BACK, 0}, {RIGHT, 0}, {FRONT, 0}, {LEFT, 0} };
        rotateSideStickers(edges, 'r');
    }
    void moveUPrime() {
        rotateFaceCounterClockwise(UP);
        FaceEdge edges[4] = { {BACK, 0}, {RIGHT, 0}, {FRONT, 0}, {LEFT, 0} };
        for (int i = 0; i < 3; i++) {
            rotateSideStickers(edges, 'r');
        }
    }

    // D: Rotate DOWN face and bottom edge rows of side faces
    void moveD() {
        rotateFaceClockwise(DOWN);
        FaceEdge edges[4] = { {FRONT, 2}, {RIGHT, 2}, {BACK, 2}, {LEFT, 2} };
        rotateSideStickers(edges, 'r');
    }
    void moveDPrime() {
        rotateFaceCounterClockwise(DOWN);
        FaceEdge edges[4] = { {FRONT, 2}, {RIGHT, 2}, {BACK, 2}, {LEFT, 2} };
        for (int i = 0; i < 3; i++) {
            rotateSideStickers(edges, 'r');
        }
    }

    // F: Rotate FRONT face and adjacent face edges (some reversed)
    void moveF() {
        rotateFaceClockwise(FRONT);
        FaceEdge edges[4] = { {UP, 2}, {RIGHT, 0}, {DOWN, 0}, {LEFT, 2} };
        bool rev[4] = { false, true, false, true };
        rotateReversedEdges(edges, 'r', rev);
    }
    void moveFPrime() {
        rotateFaceCounterClockwise(FRONT);
        FaceEdge edges[4] = { {UP, 2}, {RIGHT, 0}, {DOWN, 0}, {LEFT, 2} };
        bool rev[4] = { false, true, false, true };
        for (int i = 0; i < 3; i++) {
            rotateReversedEdges(edges, 'r', rev);
        }
    }

    // B: Rotate BACK face and opposite edges
    void moveB() {
        rotateFaceClockwise(BACK);
        FaceEdge edges[4] = { {UP, 0}, {LEFT, 0}, {DOWN, 2}, {RIGHT, 2} };
        bool rev[4] = { false, true, false, true };
        rotateReversedEdges(edges, 'r', rev);
    }
    void moveBPrime() {
        rotateFaceCounterClockwise(BACK);
        FaceEdge edges[4] = { {UP, 0}, {LEFT, 0}, {DOWN, 2}, {RIGHT, 2} };
        bool rev[4] = { false, true, false, true };
        for (int i = 0; i < 3; i++) {
            rotateReversedEdges(edges, 'r', rev);
        }
    }

    // L: Rotate LEFT face and left-side columns
    void moveL() {
        rotateFaceClockwise(LEFT);
        FaceEdge edges[4] = { {UP, 0}, {FRONT, 0}, {DOWN, 0}, {BACK, 2} };
        bool rev[4] = { false, false, false, true };
        rotateReversedEdges(edges, 'c', rev);
    }
    void moveLPrime() {
        rotateFaceCounterClockwise(LEFT);
        FaceEdge edges[4] = { {UP, 0}, {FRONT, 0}, {DOWN, 0}, {BACK, 2} };
        bool rev[4] = { false, false, false, true };
        for (int i = 0; i < 3; i++) {
            rotateReversedEdges(edges, 'c', rev);
        }
    }

    // R: Rotate RIGHT face and right-side columns
    void moveR() {
        rotateFaceClockwise(RIGHT);
        FaceEdge edges[4] = { {UP, 2}, {BACK, 0}, {DOWN, 2}, {FRONT, 2} };
        bool rev[4] = { false, true, false, false };
        rotateReversedEdges(edges, 'c', rev);
    }
    void moveRPrime() {
        rotateFaceCounterClockwise(RIGHT);
        FaceEdge edges[4] = { {UP, 2}, {BACK, 0}, {DOWN, 2}, {FRONT, 2} };
        bool rev[4] = { false, true, false, false };
        for (int i = 0; i < 3; i++) {
            rotateReversedEdges(edges, 'c', rev);
        }
    }

    // Checks whether all stickers on each face match the center color
    bool isSolved() {
        for (int f = 0; f < 6; f++) {
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    if (faces[f][i][j] != colors[f]) {
                        return false;
                    }
                }
            }
        }
        return true;
    }



    // Displays the cube in a T-shaped layout with color output
    void display(bool color = false) {
        // Top (UP/White)
        for (int i = 0; i < 3; i++) {
            std::cout << "        ";
            for (int j = 0; j < 3; j++) {
                std::cout << getColoredChar(faces[UP][i][j], color) << " ";
            }
            std::cout << "\n";
        }
        std::cout << "\n";

        // Middle row (LEFT, FRONT, RIGHT, BACK)
        for (int i = 0; i < 3; i++) {
            for (int f : {LEFT, FRONT, RIGHT, BACK}) {
                for (int j = 0; j < 3; j++) {
                    std::cout << getColoredChar(faces[f][i][j], color) << " ";
                }
                std::cout << "  ";
            }
            std::cout << "\n";
        }
        std::cout << "\n";

        // Bottom (DOWN/Yellow)
        for (int i = 0; i < 3; i++) {
            std::cout << "        ";
            for (int j = 0; j < 3; j++) {
                std::cout << getColoredChar(faces[DOWN][i][j], color) << " ";
            }
            std::cout << "\n";
        }
    }
};
#endif