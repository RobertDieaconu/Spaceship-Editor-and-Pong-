#pragma once

#include <string>

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"


namespace tema1_object2D
{

    // Create square with given bottom left corner, length and color
    Mesh* CreateSquare(const std::string& name, glm::vec3 leftBottomCorner, float length, glm::vec3 color, bool fill = false);
    Mesh* CreateMargin(const std::string& name, glm::vec3 leftBottomCorner, float height, float width, glm::vec3 color);
    Mesh* CreateSolidBlock(const std::string& name, glm::vec3 corner);
    Mesh* CreateEngineBlock(const std::string& name, glm::vec3 corner);
    Mesh* CreateCannonBlock(const std::string& name, glm::vec3 corner);
    Mesh* CreateBumperBlock(const std::string& name, glm::vec3 corner);
    Mesh* CreateStartButton(const std::string& name, glm::vec3 corner);
    Mesh* CreateRedStartButton(const std::string& name, glm::vec3 corner);
    Mesh* CreatePongPallet(const std::string& name, glm::vec3 corner, glm::vec3 color);
    Mesh* CreatePongEdgeVertical(const std::string& name, glm::vec3 corner);
    Mesh* CreatePongEdgeHorizontal(const std::string& name, glm::vec3 corner);
    Mesh* CreatePongBall(const std::string& name, glm::vec3 corner);
    Mesh* CreatePongMiddleLine(const std::string& name, glm::vec3 corner);
    Mesh* CreateLetterL(const std::string& name, glm::vec3 corner);
    Mesh* CreateLetterE(const std::string& name, glm::vec3 corner);
    Mesh* CreateLetterF(const std::string& name, glm::vec3 corner);
    Mesh* CreateLetterT(const std::string& name, glm::vec3 corner);
    Mesh* CreateDoubleDots(const std::string& name, glm::vec3 corner);
    Mesh* CreateLetterR(const std::string& name, glm::vec3 corner);
    Mesh* CreateLetterI(const std::string& name, glm::vec3 corner);
    Mesh* CreateLetterG(const std::string& name, glm::vec3 corner);
    Mesh* CreateLetterH(const std::string& name, glm::vec3 corner);
    Mesh* CreateRectangle(const std::string& name, glm::vec3 corner, float width, float height);
    Mesh* CreateSegmentVertical(const std::string& name);
    Mesh* CreateSegmentHorizontal(const std::string& name);

}
