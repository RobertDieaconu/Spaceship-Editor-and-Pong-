#pragma once

#include "components/simple_scene.h"
#include <vector>
using std::vector;

namespace m1
{
    class tema1 : public gfxc::SimpleScene
    {
    public:
        tema1();
        ~tema1();

        void Init() override;

    private:
        bool isInside(float mx, float my, float cell_limit_lower, float cell_limit_upper);
        bool isInsideGrid(float mx, float my);
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnWindowResize(int width, int height) override;
        void ResetBall();

    protected:
        float grids_margin_cornerX, grids_margin_cornerY; //coltul de unde incepe marginea de langa gridul de patrate albastre
        float marginX, marginY; //marimile laturilor marginii exterioare 
        float blocks_marginX, blocks_marginY; //marimile laturilor marginilor unde se afla blocurile
        float grids_marginX, grids_marginY; //marimile laturilor marginii de langa gridul de blocuri albastre
        float solid_block_cornerX, solid_block_cornerY; //coltul pentru randarea solid_block ului 
        float engine_block_cornerX, engine_block_cornerY; //coltul pentru randarea engine_block ului
        float cannon_block_cornerX, cannon_block_cornerY; //coltul pentru randarea cannon_block ului
        float bumper_block_cornerX, bumper_block_cornerY; //coltul pentru randarea bumper_block ului
        float green_block_cornerX, green_block_cornerY; // coltul pentru randarea green_block ului
        float solid_cellY, engine_cellY, cannon_cellY, bumper_cellY; // limitele superioare pentru celula fiecarui block
        float logicalWidth, logicalHeight;
        float centerX, centerY; // offset ul pentru randarea mesh urilor la centrul pozitiei cursorului
        float blue_cell_size = 50; //celula pentru grid
        float blue_blocks_cornerX, blue_blocks_cornerY;
        float blue_blocks_marginX, blue_blocks_marginY;
        int rows, cols;
        glm::vec2 mousePos;
        bool isDragging = false;
        Mesh* selected_block = nullptr;

        float start_buttonX, start_buttonY;

        struct PlacedBlock {
            Mesh* mesh;
            float x, y;
            float centerX, centerY;
        };

        bool blockedByEngine = false;
        bool blockedByCannon = false;
        bool blockedByBumper = false;
        bool CannonBlockedByBumper = false;
        bool BumperBlockedByBumper = false;

        bool StartButtonIsGreen = false;

        vector<PlacedBlock> placedBlocks;

        bool isVehicleConnected(const vector<PlacedBlock>& blocks, int rows, int cols);
        void RecomputeConstraints();
        bool isOnStartButton(float mx, float my);

        enum class GameState {
            Editor,
            Pong
        };

        GameState currentState = GameState::Editor;

        float edge_horizontal, edge_vertical;
        float edge_vertical_cornerX, edge_vertical_cornerY;
        float edge_horizontal_cornerX, edge_horizontal_cornerY;
        float pallet_left_cornerX, pallet_left_cornerY, pallet_right_cornerX, pallet_right_cornerY;
        float middle_lineX, middle_lineY;


        bool gameRunning = false;

        float ballX, ballY;

        float ballSpeedX = 200;  
        float ballSpeedY = 150;

        float paddleLeftY = 300;
        float paddleRightY = 300;

        float paddleWidth = 20;
        float paddleHeight = 100;

        float ballRadius = 10;

        float paddleSpeed = 300;

        int left_score, right_score;

        std::map<int, std::vector<char>> digitMap = {
    {0, {'a','b','c','d','e','f'}},
    {1, {'b','c'}},
    {2, {'a','b','g','e','d'}},
    {3, {'a','b','g','c','d'}},
    {4, {'f','g','b','c'}},
    {5, {'a','f','g','c','d'}},
    {6, {'a','f','g','e','c','d'}},
    {7, {'a','b','c'}},
    {8, {'a','b','c','d','e','f','g'}},
    {9, {'a','b','c','d','f','g'}}
        };
        void tema1::RenderDigit(int digit, float x, float y);

        bool rightScored, leftScored;
        bool gameOver;

    };
}   // namespace m1
