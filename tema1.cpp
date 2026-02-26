#include "lab_m1/tema1_var2/tema1.h"

#include <vector>
#include <iostream>

#include "lab_m1/tema1_var2/tema1_transform2D.h"
#include "lab_m1/tema1_var2/tema1_object2D.h"
#include "core/managers/resource_path.h"

#include <GLFW/glfw3.h>


using namespace std;
using namespace m1;


/*
 *  To find out more about `FrameStart`, `Update`, `FrameEnd`
 *  and the order in which they are called, see `world.cpp`.
 */


void tema1::RenderDigit(int digit, float x, float y) {
    glm::mat3 model;

    std::map<char, glm::vec2> offset = {
    {'a', {0, 35}},   
    {'g', {0, 17.5f}},   
    {'d', {0, 0}},    

    {'b', {15, 20}},  
    {'c', {15, 0}},   

    {'f', {0, 20}},   
    {'e', {0, 0}}
    };

    for (char s : digitMap[digit]) {
        model = glm::mat3(1);
        model *= tema1_transform2D::Translate(x + offset[s].x, y + offset[s].y);

        std::string meshName =
            (s == 'a' || s == 'g' || s == 'd') ? "seg" + std::string(1, toupper(s))
            : "seg" + std::string(1, toupper(s));

        RenderMesh2D(meshes[meshName], shaders["VertexColor"], model);
    }
}
void tema1::ResetBall() {
    ballX = logicalWidth / 2;
    ballY = logicalHeight / 2;

    if (gameOver) {
        ballSpeedX = 0;
        ballSpeedY = 0;
        return;
    }

    if (rightScored) {
        ballSpeedX = +200;
        ballSpeedY = (rand() % 2 == 0 ? 1 : -1) * 150;
    }
    else if (leftScored) {
        ballSpeedX = -200;
        ballSpeedY = (rand() % 2 == 0 ? 1 : -1) * 150;
    }

    rightScored = false;
    leftScored = false;
}
void tema1::RecomputeConstraints() {
    blockedByEngine = false;
    blockedByCannon = false;
    blockedByBumper = false;
    CannonBlockedByBumper = false;
    BumperBlockedByBumper = false;

    struct Loc { Mesh* mesh; int col; int row; };
    vector<Loc> locs;
    locs.reserve(placedBlocks.size());
    for (auto& pb : placedBlocks) {
        int col = (int)((pb.x - blue_blocks_cornerX) / blue_cell_size);
        int row = (int)((pb.y - blue_blocks_cornerY) / blue_cell_size);
        locs.push_back({ pb.mesh, col, row });
    }

    for (size_t i = 0; i < locs.size(); ++i) {
        for (size_t j = 0; j < locs.size(); ++j) {
            if (i == j) continue;
            const Loc& A = locs[i];
            const Loc& B = locs[j];

            if (A.mesh == meshes["engine_block"] && A.col == B.col) {
                if (A.row > B.row) blockedByEngine = true;
            }

            if (A.mesh == meshes["cannon_block"] && A.col == B.col) {
                if (A.row < B.row) blockedByCannon = true;
            }

            if (A.mesh == meshes["bumper_block"] && (A.col == B.col || A.col == B.col - 1 || A.col == B.col + 1)) {
                if (A.row < B.row) blockedByBumper = true;
            }

            if (A.mesh == meshes["cannon_block"] && B.mesh == meshes["bumper_block"]) {
                if (A.row == B.row && (A.col == B.col - 1 || A.col == B.col + 1)) {
                    CannonBlockedByBumper = true;
                }
            }

            if (A.mesh == meshes["bumper_block"] && B.mesh == meshes["bumper_block"]) {
                if (A.row == B.row && (A.col == B.col - 1 || A.col == B.col + 1)) {
                    BumperBlockedByBumper = true;
                }
            }
        }
    }

}

bool tema1::isVehicleConnected(const vector<PlacedBlock>& blocks, int rows, int cols) {
    if (blocks.empty()) return true;

    vector<vector<bool>> occupied(rows, vector<bool>(cols, false));
    for (auto& pb : blocks) {
        int r = (int)((pb.y - blue_blocks_cornerY) / blue_cell_size);
        int c = (int)((pb.x - blue_blocks_cornerX) / blue_cell_size);
        occupied[r][c] = true;
    }

    vector<vector<bool>> visited(rows, vector<bool>(cols, false));

    int startR = (int)((blocks[0].y - blue_blocks_cornerY) / blue_cell_size);
    int startC = (int)((blocks[0].x - blue_blocks_cornerX) / blue_cell_size);

    std::function<void(int, int)> dfs = [&](int r, int c) {
        if (r < 0 || r >= rows || c < 0 || c >= cols) return;
        if (!occupied[r][c] || visited[r][c]) return;
        visited[r][c] = true;
        dfs(r + 1, c);
        dfs(r - 1, c);
        dfs(r, c + 1);
        dfs(r, c - 1);
        };

    dfs(startR, startC);

    for (auto& pb : blocks) {
        int r = (int)((pb.y - blue_blocks_cornerY) / blue_cell_size);
        int c = (int)((pb.x - blue_blocks_cornerX) / blue_cell_size);
        if (!visited[r][c]) return false;
    }

    return true;
}


bool tema1::isInside(float mx, float my, float cell_limit_lower, float cell_limit_upper) {
    if (mx >= 5 && mx <= 254) {
        if (my >= cell_limit_lower && my <= cell_limit_upper) {
            return true;
        }
    }
    return false;
}

bool tema1::isOnStartButton(float mx, float my) {
    if (mx >= start_buttonX && mx <= start_buttonX + 70) {
        if (my >= start_buttonY && my <= start_buttonY + 70) {
            return true;
        }
    }
    return false;
}

bool tema1::isInsideGrid(float mx, float my) {
    return mx >= blue_blocks_cornerX &&
        mx <= blue_blocks_marginX &&
        my >= blue_blocks_cornerY &&
        my <= blue_blocks_marginY;
}
tema1::tema1()
{
    marginX = 1270;
    marginY = 710;

    blocks_marginX = 254;
    blocks_marginY = 177.5f;

    grids_marginX = 916;
    grids_marginY = 482.5f;
    grids_margin_cornerY = 55;
    grids_margin_cornerX = 309;

    solid_block_cornerX = 102;
    solid_block_cornerY = 63.75f;

    engine_block_cornerX = 102;
    engine_block_cornerY = blocks_marginY + 38.75f;

    cannon_block_cornerX = 102;
    cannon_block_cornerY = 2 * blocks_marginY + 13.75f;

    bumper_block_cornerX = 102;
    bumper_block_cornerY = 3 * blocks_marginY + 38.75f;

    green_block_cornerX = blocks_marginX + 20;
    green_block_cornerY = 3.3f * blocks_marginY;

    rows = 8;
    cols = 16;

    solid_cellY = blocks_marginY;
    engine_cellY = 2 * blocks_marginY;
    cannon_cellY = 3 * blocks_marginY;
    bumper_cellY = 4 * blocks_marginY;

    blue_blocks_cornerX = grids_margin_cornerX + 58;
    blue_blocks_cornerY = grids_margin_cornerY + 41.25f;
    blue_blocks_marginX = grids_margin_cornerX + grids_marginX - 58;
    blue_blocks_marginY = grids_margin_cornerY + grids_marginY - 41.25f;

    start_buttonX = green_block_cornerX + 850;
    start_buttonY = green_block_cornerY;

    edge_vertical = 620;
    edge_horizontal = 820;

    edge_vertical_cornerX = 230;
    edge_vertical_cornerY = 50;

    edge_horizontal_cornerX = edge_vertical_cornerX;
    edge_horizontal_cornerY = edge_vertical_cornerY;

    pallet_left_cornerX = edge_vertical_cornerX + 15;
    pallet_left_cornerY = 620 / 2.0f;
    pallet_right_cornerX = edge_vertical_cornerX + edge_horizontal - 35;
    pallet_right_cornerY = 620 / 2.0f;

    ballX = 640;
    ballY = 360;

    middle_lineX = edge_vertical_cornerX + 405;
    middle_lineY = edge_vertical_cornerY + 15;

    left_score = 0;
    right_score = 0;
    gameOver = false;
}


tema1::~tema1()
{

}


void tema1::Init()
{
    glm::ivec2 resolution = window->GetResolution();
    auto camera = GetSceneCamera();
    logicalWidth = 1280;
    logicalHeight = 720;

    camera->SetOrthographic(0, logicalWidth, 0, logicalHeight, 0.01f, 400);
    //camera->SetOrthographic(0, (float)resolution.x, 0, (float)resolution.y, 0.01f, 400);
    camera->SetPosition(glm::vec3(0, 0, 50));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);


    glm::vec3 corner = glm::vec3(5, 5, 0);

    Mesh* margin = tema1_object2D::CreateMargin("margin",
        corner,
        marginY,
        marginX,
        glm::vec3(1, 0, 0));

    AddMeshToList(margin);

    Mesh* blocks_margin = tema1_object2D::CreateMargin("blocks_margin",
        corner,
        blocks_marginY,
        blocks_marginX,
        glm::vec3(1, 0, 0));

    AddMeshToList(blocks_margin);

    Mesh* grids_margin = tema1_object2D::CreateMargin("grids_margin",
        glm::vec3(grids_margin_cornerX, grids_margin_cornerY, 0),
        grids_marginY,
        grids_marginX,
        glm::vec3(0, 0, 1));
    AddMeshToList(grids_margin);

    Mesh* solid_block = tema1_object2D::CreateSolidBlock("solid_block",
        corner);
    AddMeshToList(solid_block);

    Mesh* engine_block = tema1_object2D::CreateEngineBlock("engine_block",
        corner);
    AddMeshToList(engine_block);

    Mesh* cannon_block = tema1_object2D::CreateCannonBlock("cannon_block",
        corner);
    AddMeshToList(cannon_block);

    Mesh* bumper_block = tema1_object2D::CreateBumperBlock("bumper_block",
        corner);
    AddMeshToList(bumper_block);

    Mesh* blue_block = tema1_object2D::CreateSquare("blue_block",
        glm::vec3(grids_margin_cornerX + 63, grids_margin_cornerY + 46.25f, 0),
        40,
        glm::vec3(0, 0, 1),
        true);
    AddMeshToList(blue_block);

    Mesh* green_block = tema1_object2D::CreateSquare("green_block",
        glm::vec3(green_block_cornerX, green_block_cornerY, 0),
        70,
        glm::vec3(0, 1, 0),
        true);
    AddMeshToList(green_block);

    Mesh* start_button = tema1_object2D::CreateStartButton("start_button",
        glm::vec3(start_buttonX, start_buttonY, 0));
    AddMeshToList(start_button);

    Mesh* red_start_button = tema1_object2D::CreateRedStartButton("red_start_button",
        glm::vec3(start_buttonX, start_buttonY, 0));
    AddMeshToList(red_start_button);

    //mesh uri pentru pong

    Mesh* left_player_pallet = tema1_object2D::CreatePongPallet("left_player_pallet",
        glm::vec3(0, 0, 0),
        glm::vec3(1, 1, 0));
    AddMeshToList(left_player_pallet);

    Mesh* right_player_pallet = tema1_object2D::CreatePongPallet("right_player_pallet",
        glm::vec3(0, 0, 0),
        glm::vec3(1, 0.1f, 0));
    AddMeshToList(right_player_pallet);
    
    Mesh* edge_vertical = tema1_object2D::CreatePongEdgeVertical("edge_vertical",
        glm::vec3(edge_vertical_cornerX, edge_vertical_cornerY, 0));
    AddMeshToList(edge_vertical);

    Mesh* edge_horizontal = tema1_object2D::CreatePongEdgeHorizontal("edge_horizontal",
        glm::vec3(edge_horizontal_cornerX, edge_horizontal_cornerY, 0));
    AddMeshToList(edge_horizontal);

    Mesh* ball = tema1_object2D::CreatePongBall("ball",
        glm::vec3(0, 0, 0));
    AddMeshToList(ball);

    Mesh* middle_line = tema1_object2D::CreatePongMiddleLine("middle_line",
        glm::vec3(middle_lineX, middle_lineY, 0));
    AddMeshToList(middle_line);

    Mesh* letterL = tema1_object2D::CreateLetterL("letterL",
        glm::vec3(10, 660, 0));
    AddMeshToList(letterL);
    Mesh* letterE = tema1_object2D::CreateLetterE("letterE",
        glm::vec3(35, 660, 0));
    AddMeshToList(letterE);
    Mesh* letterF = tema1_object2D::CreateLetterF("letterF",
        glm::vec3(60, 660, 0));
    AddMeshToList(letterF);
    Mesh* letterT = tema1_object2D::CreateLetterT("letterT",
        glm::vec3(92.5f, 660, 0));
    AddMeshToList(letterT);
    Mesh* DDots = tema1_object2D::CreateDoubleDots("DDots",
        glm::vec3(110, 670, 0));
    AddMeshToList(DDots);

    Mesh* letterR = tema1_object2D::CreateLetterR("letterR",
        glm::vec3(1060, 660, 0));
    AddMeshToList(letterR);
    Mesh* letterI = tema1_object2D::CreateLetterI("letterI",
        glm::vec3(1085, 660, 0));
    AddMeshToList(letterI);
    Mesh* letterG = tema1_object2D::CreateLetterG("letterG",
        glm::vec3(1095, 660, 0));
    AddMeshToList(letterG);
    Mesh* letterH = tema1_object2D::CreateLetterH("letterH",
        glm::vec3(1120, 660, 0));
    AddMeshToList(letterH);
    Mesh* letterTT = tema1_object2D::CreateLetterT("letterTT",
        glm::vec3(1152.5f, 660, 0));
    AddMeshToList(letterTT);
    Mesh* DDDots = tema1_object2D::CreateDoubleDots("DDDots",
        glm::vec3(1170, 670, 0));
    AddMeshToList(DDDots);

    AddMeshToList(tema1_object2D::CreateSegmentHorizontal("segA"));
    AddMeshToList(tema1_object2D::CreateSegmentHorizontal("segG"));
    AddMeshToList(tema1_object2D::CreateSegmentHorizontal("segD"));

    AddMeshToList(tema1_object2D::CreateSegmentVertical("segB"));
    AddMeshToList(tema1_object2D::CreateSegmentVertical("segC"));
    AddMeshToList(tema1_object2D::CreateSegmentVertical("segF"));
    AddMeshToList(tema1_object2D::CreateSegmentVertical("segE"));
}


void tema1::FrameStart()
{
    // Clears the color buffer (using the previously set color) and depth buffer
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::ivec2 resolution = window->GetResolution();
    // Sets the screen area where to draw
    glViewport(0, 0, resolution.x, resolution.y);
}


void tema1::Update(float deltaTimeSeconds)
{

    if (currentState == GameState::Editor) {
        glm::mat3 modelMatrix = glm::mat3(1);
        RenderMesh2D(meshes["margin"], shaders["VertexColor"], modelMatrix);
        RenderMesh2D(meshes["blocks_margin"], shaders["VertexColor"], modelMatrix);
        for (int i = 0; i < 3; i++) {
            modelMatrix *= tema1_transform2D::Translate(0, blocks_marginY);
            RenderMesh2D(meshes["blocks_margin"], shaders["VertexColor"], modelMatrix);
        }
        modelMatrix = glm::mat3(1);
        RenderMesh2D(meshes["grids_margin"], shaders["VertexColor"], modelMatrix);

        modelMatrix *= tema1_transform2D::Translate(solid_block_cornerX, solid_block_cornerY);
        RenderMesh2D(meshes["solid_block"], shaders["VertexColor"], modelMatrix);

        modelMatrix = glm::mat3(1);
        modelMatrix *= tema1_transform2D::Translate(engine_block_cornerX, engine_block_cornerY);
        RenderMesh2D(meshes["engine_block"], shaders["VertexColor"], modelMatrix);

        glDisable(GL_DEPTH_TEST);

        modelMatrix = glm::mat3(1);
        modelMatrix *= tema1_transform2D::Translate(cannon_block_cornerX, cannon_block_cornerY);
        RenderMesh2D(meshes["cannon_block"], shaders["VertexColor"], modelMatrix);
        glEnable(GL_DEPTH_TEST);

        modelMatrix = glm::mat3(1);
        modelMatrix *= tema1_transform2D::Translate(bumper_block_cornerX, bumper_block_cornerY);
        RenderMesh2D(meshes["bumper_block"], shaders["VertexColor"], modelMatrix);

        modelMatrix = glm::mat3(1);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                RenderMesh2D(meshes["blue_block"], shaders["VertexColor"], modelMatrix);
                modelMatrix *= tema1_transform2D::Translate(50, 0);
            }
            modelMatrix *= tema1_transform2D::Translate(-cols * 50, 50);

        }

        modelMatrix = glm::mat3(1);
        if (placedBlocks.size() > 10) {
            modelMatrix = glm::mat3(1);
            RenderMesh2D(meshes["red_start_button"], shaders["VertexColor"], modelMatrix);
        }
        else {
            for (int i = 0; i < 10 - placedBlocks.size(); i++) {
                RenderMesh2D(meshes["green_block"], shaders["VertexColor"], modelMatrix);
                modelMatrix *= tema1_transform2D::Translate(85, 0);
            }

            RecomputeConstraints();

            vector<PlacedBlock> tempBlocks = placedBlocks;
            bool vehicleConnected = isVehicleConnected(tempBlocks, rows, cols);
            if (placedBlocks.size() < 1 || placedBlocks.size() > 10 ||
                blockedByEngine == true || blockedByCannon == true ||
                blockedByBumper == true || CannonBlockedByBumper == true ||
                BumperBlockedByBumper == true || !vehicleConnected) {
                modelMatrix = glm::mat3(1);
                StartButtonIsGreen = false;
                RenderMesh2D(meshes["red_start_button"], shaders["VertexColor"], modelMatrix);
            }
            else {
                modelMatrix = glm::mat3(1);
                StartButtonIsGreen = true;
                RenderMesh2D(meshes["start_button"], shaders["VertexColor"], modelMatrix);
            }
        }



        glDisable(GL_DEPTH_TEST);

        if (isDragging && selected_block != nullptr) {
            modelMatrix = glm::mat3(1);
            modelMatrix *= tema1_transform2D::Translate(mousePos.x - centerX, mousePos.y - centerY);

            RenderMesh2D(selected_block, shaders["VertexColor"], modelMatrix);

        }

        for (auto& pb : placedBlocks)
        {
            glm::mat3 model = glm::mat3(1);
            model *= tema1_transform2D::Translate(pb.x - pb.centerX, pb.y - pb.centerY);
            RenderMesh2D(pb.mesh, shaders["VertexColor"], model);
        }
        glEnable(GL_DEPTH_TEST);

    }
    else if (currentState == GameState::Pong) {

        if (gameOver) {
            return;
        }
        glm::mat3 modelMatrix = glm::mat3(1);
        RenderMesh2D(meshes["edge_vertical"], shaders["VertexColor"], modelMatrix);
        modelMatrix *= tema1_transform2D::Translate(edge_horizontal - 10, 0);
        RenderMesh2D(meshes["edge_vertical"], shaders["VertexColor"], modelMatrix);
        modelMatrix = glm::mat3(1);
        RenderMesh2D(meshes["edge_horizontal"], shaders["VertexColor"], modelMatrix);
        modelMatrix *= tema1_transform2D::Translate(0, edge_vertical - 10);
        RenderMesh2D(meshes["edge_horizontal"], shaders["VertexColor"], modelMatrix);
         
        //paletele

        modelMatrix = glm::mat3(1);
        modelMatrix *= tema1_transform2D::Translate(edge_horizontal_cornerX + 20, paddleLeftY);
        RenderMesh2D(meshes["left_player_pallet"], shaders["VertexColor"], modelMatrix);
        modelMatrix = glm::mat3(1);
        modelMatrix *= tema1_transform2D::Translate(edge_horizontal_cornerX + edge_horizontal - 40, paddleRightY);
        RenderMesh2D(meshes["right_player_pallet"], shaders["VertexColor"], modelMatrix);

        modelMatrix = glm::mat3(1);
        modelMatrix *= tema1_transform2D::Translate(ballX, ballY);
        RenderMesh2D(meshes["ball"], shaders["VertexColor"], modelMatrix);
        modelMatrix = glm::mat3(1);
        for (int i = 0; i < 10; i++) {
            RenderMesh2D(meshes["middle_line"], shaders["VertexColor"], modelMatrix);
            modelMatrix *= tema1_transform2D::Translate(0, 61);
        }

        if (gameRunning) {
            float accel = 5.0f;
            float speedIncrease = accel * deltaTimeSeconds;
            if (ballSpeedX > 0) ballSpeedX += speedIncrease;
            else ballSpeedX -= speedIncrease;

            if (ballSpeedY > 0) ballSpeedY += speedIncrease;
            else ballSpeedY -= speedIncrease;

            ballX += ballSpeedX * deltaTimeSeconds;
            ballY += ballSpeedY * deltaTimeSeconds;

            if (ballY + ballRadius >= 660) {
                ballY = 660 - ballRadius;
                ballSpeedY *= -1;
            }

            if (ballY - ballRadius <= 60)
            {
                ballY = 60 + ballRadius;
                ballSpeedY *= -1;
            }
        }

        float paddleLeftBottom = paddleLeftY;
        float paddleLeftTop = paddleLeftY + paddleHeight;
        float paddleLeftX = edge_horizontal_cornerX + 20;
        float paddleLeftRight = paddleLeftX + paddleWidth;


        if (ballX - ballRadius <= paddleLeftRight &&
            ballY >= paddleLeftBottom &&
            ballY <= paddleLeftTop)
        {
            ballX = paddleLeftRight + ballRadius;
            ballSpeedX *= -1;
        }

        float paddleRightBottom = paddleRightY;
        float paddleRightTop = paddleRightY + paddleHeight;
        float paddleRightX = edge_horizontal_cornerX + edge_horizontal - 40;
        float paddleRightLeft = paddleRightX;

        if (ballX + ballRadius >= paddleRightLeft &&
            ballY >= paddleRightBottom &&
            ballY <= paddleRightTop)
        {
            ballX = paddleRightLeft - ballRadius;
            ballSpeedX *= -1;
        }

        if (ballX < edge_vertical_cornerX + 10) {
            right_score++;
            rightScored = true;

            if (right_score >= 5) {
                gameOver = true;
            }
            ResetBall();
        }
        if (ballX > edge_vertical_cornerX + edge_horizontal - 10) {
            left_score++;
            leftScored = true;

            if (left_score >= 5) {
                gameOver = true;
            }

            ResetBall();
        }

        modelMatrix = glm::mat3(1);
        RenderMesh2D(meshes["letterL"], shaders["VertexColor"], modelMatrix);
        RenderMesh2D(meshes["letterE"], shaders["VertexColor"], modelMatrix);
        RenderMesh2D(meshes["letterF"], shaders["VertexColor"], modelMatrix);
        RenderMesh2D(meshes["letterT"], shaders["VertexColor"], modelMatrix);
        RenderMesh2D(meshes["DDots"], shaders["VertexColor"], modelMatrix);
        RenderMesh2D(meshes["letterR"], shaders["VertexColor"], modelMatrix);
        RenderMesh2D(meshes["letterI"], shaders["VertexColor"], modelMatrix);
        RenderMesh2D(meshes["letterG"], shaders["VertexColor"], modelMatrix);
        RenderMesh2D(meshes["letterH"], shaders["VertexColor"], modelMatrix);
        RenderMesh2D(meshes["letterTT"], shaders["VertexColor"], modelMatrix);
        RenderMesh2D(meshes["DDDots"], shaders["VertexColor"], modelMatrix);


        RenderDigit(left_score, 125, 660);
        RenderDigit(right_score, 1185, 660);
    }
    
}


/*
 *  These are callback functions. To find more about callbacks and
 *  how they behave, see `input_controller.h`.
 */


void tema1::OnInputUpdate(float deltaTime, int mods)
{
    if (window->KeyHold(GLFW_KEY_W))
        paddleLeftY += paddleSpeed * deltaTime;

    if (window->KeyHold(GLFW_KEY_S))
        paddleLeftY -= paddleSpeed * deltaTime;

    if (window->KeyHold(GLFW_KEY_UP))
        paddleRightY += paddleSpeed * deltaTime;

    if (window->KeyHold(GLFW_KEY_DOWN))
        paddleRightY -= paddleSpeed * deltaTime;

    // limite pentru a nu iesi din ecran
    paddleLeftY = glm::clamp(paddleLeftY, edge_vertical_cornerY + 15, edge_vertical_cornerY + edge_vertical - 15 - paddleHeight);
    paddleRightY = glm::clamp(paddleRightY, edge_vertical_cornerY + 15, edge_vertical_cornerY + edge_vertical - 15 - paddleHeight);
}

void tema1::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    if (!isDragging) return;
    glm::ivec2 resolution = window->GetResolution();

    float mx = mouseX * (logicalWidth / (float)resolution.x);
    float my = (resolution.y - mouseY) * (logicalHeight / (float)resolution.y);

    mousePos = glm::vec2(mx, my);
}


void tema1::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    bool left = (button == GLFW_MOUSE_BUTTON_LEFT) || (button == 1);
    bool right = (button == GLFW_MOUSE_BUTTON_RIGHT) || (button == 2);

    glm::ivec2 resolution = window->GetResolution();
    float mx = mouseX * (logicalWidth / (float)resolution.x);
    float my = (resolution.y - mouseY) * (logicalHeight / (float)resolution.y);

    if (left) {
        isDragging = true;
        selected_block = nullptr;
        centerX = 25;
        centerY = 25;

        if (isInside(mx, my, 5, solid_cellY)) {
            selected_block = meshes["solid_block"];
            return;
        }
        if (isInside(mx, my, solid_cellY, engine_cellY)) {
            selected_block = meshes["engine_block"];
            centerX = 25;
            centerY = 75;
            return;
        }
        if (isInside(mx, my, engine_cellY, cannon_cellY)) {
            selected_block = meshes["cannon_block"];
            return;
        }
        if (isInside(mx, my, cannon_cellY, bumper_cellY)) {
            selected_block = meshes["bumper_block"];
            return;
        }
        vector<PlacedBlock> tempBlocks = placedBlocks;
        bool vehicleConnected = isVehicleConnected(tempBlocks, rows, cols);
        if (isOnStartButton(mx, my) && vehicleConnected && StartButtonIsGreen) {
            currentState = GameState::Pong;
            gameRunning = true;
        }
    }
    if (right) {
        if (!isInsideGrid(mx, my)) {
            return; 
        }

        float localX = mx - blue_blocks_cornerX;
        float localY = my - blue_blocks_cornerY;
         
        int col = (int)(localX / blue_cell_size);
        int row = (int)(localY / blue_cell_size);


        float cellCenterX = blue_blocks_cornerX + col * blue_cell_size + blue_cell_size / 2;
        float cellCenterY = blue_blocks_cornerY + row * blue_cell_size + blue_cell_size / 2;

        for (auto it = placedBlocks.begin(); it != placedBlocks.end(); ++it) {
            float blockX = it->x;
            float blockY = it->y;

            float epsilon = 1.0f;
            if (fabs(blockX - cellCenterX) < epsilon && fabs(blockY - cellCenterY) < epsilon) {
                placedBlocks.erase(it);
                RecomputeConstraints();
                break;
            }
        }
    }
}


void tema1::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    bool left = (button == GLFW_MOUSE_BUTTON_LEFT) || (button == 1);
    if (left && selected_block != nullptr) {
        isDragging = false;

        glm::ivec2 resolution = window->GetResolution();
        float mx = mouseX * (logicalWidth / (float)resolution.x);
        float my = (resolution.y - mouseY) * (logicalHeight / (float)resolution.y);

        if (isInsideGrid(mx, my)) {
            float localX = mx - blue_blocks_cornerX;
            float localY = my - blue_blocks_cornerY;

            int col = (int)(localX / blue_cell_size);
            int row = (int)(localY / blue_cell_size);

            float snappedX = blue_blocks_cornerX + col * blue_cell_size + blue_cell_size / 2;
            float snappedY = blue_blocks_cornerY + row * blue_cell_size + blue_cell_size / 2;

            float offsetX = centerX + 5;
            float offsetY = centerY + 5;

            blockedByEngine = false;
            blockedByCannon = false;
            blockedByBumper = false;
            CannonBlockedByBumper = false;
            BumperBlockedByBumper = false;

            //verificare sa nu fie nimic sub un engine

            for (auto& pb : placedBlocks) {
                int pbCol = (int)((pb.x - blue_blocks_cornerX) / blue_cell_size);
                int pbRow = (int)((pb.y - blue_blocks_cornerY) / blue_cell_size);

                if (pbCol == col && pb.mesh == meshes["engine_block"]) {
                    if (pbRow > row) {
                        blockedByEngine = true;
                        break;
                    }
                    
                }
            }

            //verificare sa nu fie nimic deasupra cannon ului

            for (auto& pb : placedBlocks) {
                int pbCol = (int)((pb.x - blue_blocks_cornerX) / blue_cell_size);
                int pbRow = (int)((pb.y - blue_blocks_cornerY) / blue_cell_size);

                if (pbCol == col && pb.mesh == meshes["cannon_block"]) {
                    if (pbRow < row) {
                        blockedByCannon = true;
                        break;
                    }
                }
            }

            //aici se termina verificarea cannon
            
            //verificare sa nu fie nimic deasupra bumper ului


            for (auto& pb : placedBlocks) {
                int pbCol = (int)((pb.x - blue_blocks_cornerX) / blue_cell_size);
                int pbRow = (int)((pb.y - blue_blocks_cornerY) / blue_cell_size);

                if (pbCol == col || pbCol == col - 1 || pbCol == col + 1) {
                    if (pb.mesh == meshes["bumper_block"]) {
                        if (pbRow < row) {
                            blockedByBumper = true;
                            break;
                        }
                    }
                }
            }

            //aici se termina verificarea bumper ului
           
            if (selected_block == meshes["cannon_block"]) {
                if (row >= 0 && row <= rows - 3) {

                    bool cellOccupied = false;
                    for (auto& pb : placedBlocks) {
                        int pbCol = (int)((pb.x - blue_blocks_cornerX) / blue_cell_size);
                        int pbRow = (int)((pb.y - blue_blocks_cornerY) / blue_cell_size);
                        if (pbCol == col && pbRow == row) {
                            cellOccupied = true;
                            break;
                        }
                    }

                    for (auto& pb : placedBlocks) {
                        int pbCol = (int)((pb.x - blue_blocks_cornerX) / blue_cell_size);
                        int pbRow = (int)((pb.y - blue_blocks_cornerY) / blue_cell_size);

                        if (pb.mesh == meshes["bumper_block"]) {
                            if (row == pbRow) {
                                if (col == pbCol - 1 || col == pbCol + 1) {
                                    CannonBlockedByBumper = true;
                                    break;
                                }
                            }
                        }
                    }

                    if (!cellOccupied) {
                        placedBlocks.push_back({ selected_block, snappedX, snappedY, offsetX, offsetY });
                        RecomputeConstraints();
                    }
                }
            } else if (selected_block == meshes["engine_block"]) {
                if (row >= 1) {

                    bool cellOccupied = false;
                    for (auto& pb : placedBlocks) {
                        int pbCol = (int)((pb.x - blue_blocks_cornerX) / blue_cell_size);
                        int pbRow = (int)((pb.y - blue_blocks_cornerY) / blue_cell_size);
                        if (pbCol == col && pbRow == row) {
                            cellOccupied = true;
                            break;
                        }
                    }
                    if (!cellOccupied) {
                        placedBlocks.push_back({ selected_block, snappedX, snappedY, offsetX, offsetY });
                        RecomputeConstraints();

                    }
                }
            } else if (selected_block == meshes["bumper_block"]) {
                if (row <= rows - 2 && col >= 1 && col <= cols - 2) {
                    bool cellOccupied = false;
                    for (auto& pb : placedBlocks) {
                        int pbCol = (int)((pb.x - blue_blocks_cornerX) / blue_cell_size);
                        int pbRow = (int)((pb.y - blue_blocks_cornerY) / blue_cell_size);
                        if (pbCol == col && pbRow == row) {
                            cellOccupied = true;
                            break;
                        }
                    }

                    for (auto& pb : placedBlocks) {
                        int pbCol = (int)((pb.x - blue_blocks_cornerX) / blue_cell_size);
                        int pbRow = (int)((pb.y - blue_blocks_cornerY) / blue_cell_size);

                        if (pb.mesh == meshes["cannon_block"]) {
                            if (row == pbRow) {
                                if (col == pbCol - 1 || col == pbCol + 1) {
                                    BumperBlockedByBumper = true;
                                    break;
                                }
                            }
                        }
                    }

                    for (auto& pb : placedBlocks) {
                        int pbCol = (int)((pb.x - blue_blocks_cornerX) / blue_cell_size);
                        int pbRow = (int)((pb.y - blue_blocks_cornerY) / blue_cell_size);

                        if (pb.mesh == meshes["bumper_block"]) {
                            if (row == pbRow) {
                                if (col == pbCol - 1 || col == pbCol + 1) {
                                    CannonBlockedByBumper = true;
                                    break;
                                }
                            }
                        }
                    }

                    if (!cellOccupied) {
                        placedBlocks.push_back({ selected_block, snappedX, snappedY, offsetX, offsetY });
                        RecomputeConstraints();

                    }

                }
            } else if (selected_block == meshes["solid_block"]) {
                bool cellOccupied = false;
                for (auto& pb : placedBlocks) {
                    int pbCol = (int)((pb.x - blue_blocks_cornerX) / blue_cell_size);
                    int pbRow = (int)((pb.y - blue_blocks_cornerY) / blue_cell_size);
                    if (pbCol == col && pbRow == row) {
                        cellOccupied = true;
                        break;
                    }
                }
                if (!cellOccupied) {
                    placedBlocks.push_back({ selected_block, snappedX, snappedY, offsetX, offsetY });
                    RecomputeConstraints();

                }
            }
        }
        selected_block = nullptr;
    }
}

void tema1::OnWindowResize(int width, int height)
{
    glViewport(0, 0, width, height);
}
