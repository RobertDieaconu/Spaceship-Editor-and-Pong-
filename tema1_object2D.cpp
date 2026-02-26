#include "tema1_object2D.h"

#include <vector>

#include "core/engine.h"
#include "utils/gl_utils.h"

Mesh* tema1_object2D::CreateSquare(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float length,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length, 0, 0), color),
        VertexFormat(corner + glm::vec3(length, length, 0), color),
        VertexFormat(corner + glm::vec3(0, length, 0), color)
    };

    Mesh* square = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 3 };

    if (!fill) {
        square->SetDrawMode(GL_LINE_LOOP);
    }
    else {

        indices.push_back(0);
        indices.push_back(2);
    }

    square->InitFromData(vertices, indices);
    return square;
}

Mesh* tema1_object2D::CreateMargin(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float height,
    float width,
    glm::vec3 color
)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices = {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(width, 0, 0), color),
        VertexFormat(corner + glm::vec3(width, height, 0), color),
        VertexFormat(corner + glm::vec3(0, height, 0), color)
    };

    Mesh* margin = new Mesh(name);

    std::vector<unsigned int> indices =
    {
        0, 1, 2, 3
    };

    margin->SetDrawMode(GL_LINE_LOOP);
    margin->InitFromData(vertices, indices);

    return margin;
}

Mesh* tema1_object2D::CreateSolidBlock(
    const std::string& name,
    glm::vec3 corner
)
{
    glm::vec3 color = glm::vec3(0.5f, 0.5f, 0.5f);
    float length = 50;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length, 0, 0), color),
        VertexFormat(corner + glm::vec3(length, length, 0), color),
        VertexFormat(corner + glm::vec3(0, length, 0), color)
    };

    Mesh* solid_block = new Mesh(name);

    std::vector<unsigned int> indices =
    {
        0, 3, 2,
        0, 2, 1
    };

    solid_block->SetDrawMode(GL_TRIANGLES);
    solid_block->InitFromData(vertices, indices);
    return solid_block;
}

Mesh* tema1_object2D::CreateEngineBlock(
    const std::string& name,
    glm::vec3 corner
)
{
    glm::vec3 fire_color = glm::vec3(1, 0.5f, 0);
    glm::vec3 engine_color = glm::vec3(0.6f, 0.25f, 0);

    float length = 50;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner + glm::vec3(5, 0, 0), fire_color),
        VertexFormat(corner + glm::vec3(5, length , 0), fire_color),
        VertexFormat(corner + glm::vec3(length - 5 ,length , 0), fire_color),
        VertexFormat(corner + glm::vec3(length - 5 ,0 , 0), fire_color),
        VertexFormat(corner + glm::vec3((float)length / 2 ,0 , 0), fire_color),
        VertexFormat(corner + glm::vec3((float)length / 2 ,length , 0), fire_color),

        VertexFormat(corner + glm::vec3(0, length, 0), engine_color),
        VertexFormat(corner + glm::vec3(0, 2 * length, 0), engine_color),
        VertexFormat(corner + glm::vec3(length, 2 * length, 0), engine_color),
        VertexFormat(corner + glm::vec3(length, length, 0), engine_color)
    };

    Mesh* engine_block = new Mesh(name);

    std::vector<unsigned int> indices =
    {
        //fire
        0, 1, 5,
        4, 1, 2,
        3, 5, 2,
        //engine
        6, 7, 8,
        6, 8, 9

    };

    engine_block->SetDrawMode(GL_TRIANGLES);
    engine_block->InitFromData(vertices, indices);

    return engine_block;
}

Mesh* tema1_object2D::CreateCannonBlock(
    const std::string& name,
    glm::vec3 corner
)
{
    float S = 50.0f;
    glm::vec3 color_semicircle = glm::vec3(0.45f, 0.52f, 0.58f);
    glm::vec3 color_block = glm::vec3(0.50f, 0.52f, 0.50f);
    glm::vec3 color_pipe = glm::vec3(0.20f, 0.20f, 0.20f);

    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    glm::vec3 A = corner;
    glm::vec3 B = corner + glm::vec3(S, 0, 0);
    glm::vec3 C = corner + glm::vec3(S, S / 2.0f, 0);
    glm::vec3 D = corner + glm::vec3(0, S / 2.0f, 0);

    vertices.push_back(VertexFormat(A, color_block));
    vertices.push_back(VertexFormat(B, color_block));
    vertices.push_back(VertexFormat(C, color_block));
    vertices.push_back(VertexFormat(D, color_block));

    std::vector<unsigned int> squareIdx =
    {
        0, 1, 2,
        0, 2, 3
    };

    float radius = S / 2.0f;
    glm::vec3 center = glm::vec3(corner.x + radius, corner.y + radius, 0);

    const int segments = 30;
    unsigned int baseIndex = static_cast<unsigned int>(vertices.size());

    vertices.push_back(VertexFormat(center, color_semicircle));

    for (int i = 0; i <= segments; ++i) {
        float angle = static_cast<float>(M_PI) * static_cast<float>(i) / static_cast<float>(segments);
        float x = center.x + radius * cosf(angle);
        float y = center.y + radius * sinf(angle);
        vertices.push_back(VertexFormat(glm::vec3(x, y, 0), color_semicircle));
    }

    for (int i = 0; i < segments; ++i) {
        indices.push_back(baseIndex);
        indices.push_back(baseIndex + i + 1);
        indices.push_back(baseIndex + i + 2);
    }

    glm::vec3 T1 = corner + glm::vec3(5, S / 2.0f, 0);
    glm::vec3 T2 = corner + glm::vec3(S - 5, S / 2.0f, 0);
    glm::vec3 T3 = corner + glm::vec3(S - 5, 3 * S, 0);
    glm::vec3 T4 = corner + glm::vec3(5, 3 * S, 0);
    glm::vec3 T5 = corner + glm::vec3(S, 3 * S, 0);
    glm::vec3 T6 = corner + glm::vec3(0, 3 * S, 0);
    glm::vec3 T7 = corner + glm::vec3(5, (3 * S) - 15, 0);
    glm::vec3 T8 = corner + glm::vec3(S - 5, (3 * S) - 15, 0);

    vertices.push_back(VertexFormat(T1, color_pipe));
    vertices.push_back(VertexFormat(T2, color_pipe));
    vertices.push_back(VertexFormat(T3, color_pipe));
    vertices.push_back(VertexFormat(T4, color_pipe));
    vertices.push_back(VertexFormat(T5, color_pipe));
    vertices.push_back(VertexFormat(T6, color_pipe));
    vertices.push_back(VertexFormat(T7, color_pipe));
    vertices.push_back(VertexFormat(T8, color_pipe));

    std::vector<unsigned int> pipeIdx = {
        (unsigned)vertices.size() - 8, (unsigned)vertices.size() - 7, (unsigned)vertices.size() - 6,
        (unsigned)vertices.size() - 8, (unsigned)vertices.size() - 6, (unsigned)vertices.size() - 5,
        (unsigned)vertices.size() - 2, (unsigned)vertices.size() - 5, (unsigned)vertices.size() - 3,
        (unsigned)vertices.size() - 1, (unsigned)vertices.size() - 4, (unsigned)vertices.size() - 6

    };

    Mesh* cannon = new Mesh(name);
    cannon->SetDrawMode(GL_TRIANGLES);

    std::vector<unsigned int> allIdx = squareIdx;
    allIdx.insert(allIdx.end(), pipeIdx.begin(), pipeIdx.end());
    allIdx.insert(allIdx.end(), indices.begin(), indices.end());
    

    cannon->InitFromData(vertices, allIdx);
    return cannon;
}

Mesh* tema1_object2D::CreateBumperBlock(
    const std::string& name,
    glm::vec3 leftBottomCorner
)
{
    glm::vec3 corner = leftBottomCorner;
    float S = 50.0f;
    glm::vec3 color_block = glm::vec3(0.50f, 0.52f, 0.50f);
    glm::vec3 color_bumper = glm::vec3(0.73f, 0.50f, 0.05f);

    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    glm::vec3 A = corner;
    glm::vec3 B = corner + glm::vec3(S, 0, 0);
    glm::vec3 C = corner + glm::vec3(S, S, 0);
    glm::vec3 D = corner + glm::vec3(0, S, 0);

    vertices.push_back(VertexFormat(A, color_block));
    vertices.push_back(VertexFormat(B, color_block));
    vertices.push_back(VertexFormat(C, color_block));
    vertices.push_back(VertexFormat(D, color_block));

    std::vector<unsigned int> squareIdx =
    {
        0, 1, 2,
        0, 2, 3
    };

    float radiusX = S * 1.5f;
    float radiusY = S;

    glm::vec3 center = glm::vec3(corner.x + S / 2.0f, corner.y + S, 0);

    const int segments = 30;
    unsigned int baseIndex = static_cast<unsigned int>(vertices.size());

    vertices.push_back(VertexFormat(center, color_bumper));


    for (int i = 0; i <= segments; ++i) {
        float angle = static_cast<float>(M_PI) * static_cast<float>(i) / static_cast<float>(segments);
        float x = center.x + radiusX * cosf(angle);
        float y = center.y + radiusY * sinf(angle);
        vertices.push_back(VertexFormat(glm::vec3(x, y, 0), color_bumper));
    }

    for (int i = 0; i < segments; ++i) {
        indices.push_back(baseIndex);  
        indices.push_back(baseIndex + i + 1);  
        indices.push_back(baseIndex + i + 2); 
    }

    std::vector<unsigned int> allIdx = squareIdx;
    allIdx.insert(allIdx.end(), indices.begin(), indices.end());

    Mesh* bumper = new Mesh(name);
    bumper->SetDrawMode(GL_TRIANGLES);


    bumper->InitFromData(vertices, allIdx);

    return bumper;
}

Mesh* tema1_object2D::CreateStartButton(
    const std::string& name,
    glm::vec3 corner
)
{

    glm::vec3 color = glm::vec3(0, 1, 0);

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(70, 0, 0), color),
        VertexFormat(corner + glm::vec3(70, 70, 0), color),
        VertexFormat(corner + glm::vec3(0, 70, 0), color)
    };
    Mesh* start_button = new Mesh(name);

    std::vector<unsigned int> indices =
    {
        0, 3, 1,
        0, 3, 2
    };
    start_button->SetDrawMode(GL_TRIANGLES);
    start_button->InitFromData(vertices, indices);
    return start_button;
}

Mesh* tema1_object2D::CreateRedStartButton(
    const std::string& name,
    glm::vec3 corner
)
{

    glm::vec3 color = glm::vec3(1, 0, 0);

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(70, 0, 0), color),
        VertexFormat(corner + glm::vec3(70, 70, 0), color),
        VertexFormat(corner + glm::vec3(0, 70, 0), color)
    };
    Mesh* start_button = new Mesh(name);

    std::vector<unsigned int> indices =
    {
        0, 3, 1,
        0, 3, 2
    };
    start_button->SetDrawMode(GL_TRIANGLES);
    start_button->InitFromData(vertices, indices);
    return start_button;
}

Mesh* tema1_object2D::CreatePongPallet(
    const std::string& name,
    glm::vec3 corner,
    glm::vec3 color
)
{
    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(20, 0, 0), color),
        VertexFormat(corner + glm::vec3(20, 100, 0), color),
        VertexFormat(corner + glm::vec3(0, 100, 0), color)
    };

    Mesh* pallet = new Mesh(name);

    std::vector<unsigned int> indices =
    {
        0, 1, 2,
        0, 2, 3
    };

    pallet->SetDrawMode(GL_TRIANGLES);
    pallet->InitFromData(vertices, indices);
    return pallet;
}

Mesh* tema1_object2D::CreatePongEdgeVertical(
    const std::string& name,
    glm::vec3 corner
)
{
    glm::vec3 color = glm::vec3(1, 1, 1);
    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(10, 0, 0), color),
        VertexFormat(corner + glm::vec3(10, 620, 0), color),
        VertexFormat(corner + glm::vec3(0, 620, 0), color)
    };

    Mesh* edge_vertical = new Mesh(name);

    std::vector<unsigned int> indices =
    {
        0, 1, 2,
        0, 2, 3
    };

    edge_vertical->SetDrawMode(GL_TRIANGLES);
    edge_vertical->InitFromData(vertices, indices);
    return edge_vertical;
}

Mesh* tema1_object2D::CreatePongEdgeHorizontal(
    const std::string& name,
    glm::vec3 corner
)
{
    glm::vec3 color = glm::vec3(1, 1, 1);
    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(820, 0, 0), color),
        VertexFormat(corner + glm::vec3(820, 10, 0), color),
        VertexFormat(corner + glm::vec3(0, 10, 0), color)
    };

    Mesh* edge_horizontal = new Mesh(name);

    std::vector<unsigned int> indices =
    {
        0, 1, 2,
        0, 2, 3
    };

    edge_horizontal->SetDrawMode(GL_TRIANGLES);
    edge_horizontal->InitFromData(vertices, indices);
    return edge_horizontal;
}

Mesh* tema1_object2D::CreatePongBall(
    const std::string& name,
    glm::vec3 center
)
{
    glm::vec3 color = glm::vec3(1, 0.5f, 0);
    float radius = 10;

    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    vertices.push_back(VertexFormat(center, color));

    const int segments = 20;

    for (int i = 0; i <= segments; i++) {
        float angle = i * 2.0f * M_PI / segments;
        float x = center.x + radius * cos(angle);
        float y = center.y + radius * sin(angle);

        vertices.push_back(VertexFormat(glm::vec3(x, y, 0), color));
        indices.push_back(i + 1);
    }

    for (int i = 1; i <= segments; i++) {
        indices.push_back(0);
        indices.push_back(i);
        indices.push_back(i + 1);
    }

    Mesh* ball = new Mesh(name);
    ball->InitFromData(vertices, indices);
    return ball;
}

Mesh* tema1_object2D::CreatePongMiddleLine(
    const std::string& name,
    glm::vec3 corner
)
{
    glm::vec3 color = glm::vec3(0.5f, 0.5f, 0.5f);
    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(10, 0, 0), color),
        VertexFormat(corner + glm::vec3(10, 40, 0), color),
        VertexFormat(corner + glm::vec3(0, 40, 0), color)
    };

    Mesh* middle_line = new Mesh(name);

    std::vector<unsigned int> indices =
    {
        0, 1, 2,
        0, 2, 3
    };

    middle_line->SetDrawMode(GL_TRIANGLES);
    middle_line->InitFromData(vertices, indices);
    return middle_line;
}

Mesh* tema1_object2D::CreateLetterL(
    const std::string& name,
    glm::vec3 corner
)
{
    glm::vec3 color = glm::vec3(1, 1, 1);
    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(0, 5, 0), color),
        VertexFormat(corner + glm::vec3(0, 40, 0), color),
        VertexFormat(corner + glm::vec3(5, 40, 0), color),
        VertexFormat(corner + glm::vec3(5, 0, 0), color),
        VertexFormat(corner + glm::vec3(20, 0, 0), color),
        VertexFormat(corner + glm::vec3(20, 5, 0), color)
    };

    Mesh* L = new Mesh(name);
      
    std::vector<unsigned int> indices =
    {
        0, 3, 2,
        0, 4, 3,
        0, 6, 1, 
        0, 5, 6
    };

    L->SetDrawMode(GL_TRIANGLES);
    L->InitFromData(vertices, indices);
    return L;
}

Mesh* tema1_object2D::CreateLetterE(
    const std::string& name,
    glm::vec3 corner
)
{
    glm::vec3 color = glm::vec3(1, 1, 1);
    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(0, 5, 0), color),
        VertexFormat(corner + glm::vec3(0, 17.5f, 0), color),
        VertexFormat(corner + glm::vec3(0, 22.5f, 0), color),
        VertexFormat(corner + glm::vec3(0, 35, 0), color),
        VertexFormat(corner + glm::vec3(0, 40, 0), color),
        VertexFormat(corner + glm::vec3(5, 40, 0), color),
        VertexFormat(corner + glm::vec3(5, 0, 0), color),
        VertexFormat(corner + glm::vec3(20, 0, 0), color),
        VertexFormat(corner + glm::vec3(20, 5, 0), color),
        VertexFormat(corner + glm::vec3(15, 17.5f, 0), color),
        VertexFormat(corner + glm::vec3(15, 22.5f, 0), color),
        VertexFormat(corner + glm::vec3(20, 35, 0), color),
        VertexFormat(corner + glm::vec3(20, 40, 0), color)
    };

    Mesh* E = new Mesh(name);

    std::vector<unsigned int> indices =
    {
        0, 6, 5,
        0, 7, 6,
        0, 8, 9,
        0, 9, 1,
        2, 10, 11,
        2, 11, 3,
        4, 12, 13,
        4, 13, 5
    };

    E->SetDrawMode(GL_TRIANGLES);
    E->InitFromData(vertices, indices);
    return E;
}

Mesh* tema1_object2D::CreateLetterF(
    const std::string& name,
    glm::vec3 corner
)
{
    glm::vec3 color = glm::vec3(1, 1, 1);
    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(0, 5, 0), color),
        VertexFormat(corner + glm::vec3(0, 17.5f, 0), color),
        VertexFormat(corner + glm::vec3(0, 22.5f, 0), color),
        VertexFormat(corner + glm::vec3(0, 35, 0), color),
        VertexFormat(corner + glm::vec3(0, 40, 0), color),
        VertexFormat(corner + glm::vec3(5, 40, 0), color),
        VertexFormat(corner + glm::vec3(5, 0, 0), color),
        VertexFormat(corner + glm::vec3(20, 0, 0), color),
        VertexFormat(corner + glm::vec3(20, 5, 0), color),
        VertexFormat(corner + glm::vec3(15, 17.5f, 0), color),
        VertexFormat(corner + glm::vec3(15, 22.5f, 0), color),
        VertexFormat(corner + glm::vec3(20, 35, 0), color),
        VertexFormat(corner + glm::vec3(20, 40, 0), color)
    };

    Mesh* F = new Mesh(name);

    std::vector<unsigned int> indices =
    {
        0, 6, 5,
        0, 7, 6,
        2, 10, 11,
        2, 11, 3,
        4, 12, 13,
        4, 13, 5
    };

    F->SetDrawMode(GL_TRIANGLES);
    F->InitFromData(vertices, indices);
    return F;
}
Mesh* tema1_object2D::CreateLetterT(
    const std::string& name,
    glm::vec3 corner
)
{
    glm::vec3 color = glm::vec3(1, 1, 1);
    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(0, 40, 0), color),
        VertexFormat(corner + glm::vec3(5, 40, 0), color),
        VertexFormat(corner + glm::vec3(5, 0, 0), color),
        VertexFormat(corner + glm::vec3(12.5f, 40, 0), color),
        VertexFormat(corner + glm::vec3(12.5f, 35, 0), color),
        VertexFormat(corner + glm::vec3(-7.5f, 35, 0), color),
        VertexFormat(corner + glm::vec3(-7.5f, 40, 0), color),
            
    };

    Mesh* T = new Mesh(name);

    std::vector<unsigned int> indices =
    {
        0, 3, 2,
        0, 2, 1,
        6, 5, 4,
        6, 4, 7
    };

    T->SetDrawMode(GL_TRIANGLES);
    T->InitFromData(vertices, indices);
    return T;
}
Mesh* tema1_object2D::CreateDoubleDots(
    const std::string& name,
    glm::vec3 corner
)
{
    glm::vec3 color = glm::vec3(1, 1, 1);
    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(0, 5, 0), color),
        VertexFormat(corner + glm::vec3(0, 15, 0), color),
        VertexFormat(corner + glm::vec3(0, 20, 0), color),
        VertexFormat(corner + glm::vec3(5, 20, 0), color),
        VertexFormat(corner + glm::vec3(5, 15, 0), color),
        VertexFormat(corner + glm::vec3(5, 5, 0), color),
        VertexFormat(corner + glm::vec3(5, 0, 0), color)

            
    };

    Mesh* DDots = new Mesh(name);

    std::vector<unsigned int> indices =
    {
        0, 6, 1,
        0, 7, 6,
        2, 4, 3,
        2, 5, 4
    };

    DDots->SetDrawMode(GL_TRIANGLES);
    DDots->InitFromData(vertices, indices);
    return DDots;
}

Mesh* tema1_object2D::CreateLetterR(
    const std::string& name,
    glm::vec3 corner
)
{
    glm::vec3 color = glm::vec3(1, 1, 1);
    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(0, 17.5f, 0), color),
        VertexFormat(corner + glm::vec3(0, 22.5f, 0), color),
        VertexFormat(corner + glm::vec3(0, 35, 0), color),
        VertexFormat(corner + glm::vec3(0, 40, 0), color),
        VertexFormat(corner + glm::vec3(5, 40, 0), color),
        VertexFormat(corner + glm::vec3(15, 40, 0), color),
        VertexFormat(corner + glm::vec3(20, 40, 0), color),
        VertexFormat(corner + glm::vec3(20, 35, 0), color),
        VertexFormat(corner + glm::vec3(20, 22.5f, 0), color),
        VertexFormat(corner + glm::vec3(20, 17.5f, 0), color),
        VertexFormat(corner + glm::vec3(15, 17.5f, 0), color),
        VertexFormat(corner + glm::vec3(5, 22.5f, 0), color),
        VertexFormat(corner + glm::vec3(20, 0, 0), color),
        VertexFormat(corner + glm::vec3(15, 0, 0), color),
        VertexFormat(corner + glm::vec3(5, 0, 0), color),


    };

    Mesh* R = new Mesh(name);

    std::vector<unsigned int> indices =
    {
        0, 5, 4,
        0, 15, 5,
        3, 8, 7,
        3, 7, 4,
        11, 10, 7,
        11, 7, 6,
        1, 10, 9,
        1, 9, 2,
        2, 14, 13,
        2, 13, 12
    };

    R->SetDrawMode(GL_TRIANGLES);
    R->InitFromData(vertices, indices);
    return R;
}
Mesh* tema1_object2D::CreateLetterI(
    const std::string& name,
    glm::vec3 corner
)
{
    glm::vec3 color = glm::vec3(1, 1, 1);
    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(0, 40, 0), color),
        VertexFormat(corner + glm::vec3(5, 40, 0), color),
        VertexFormat(corner + glm::vec3(5, 0, 0), color),



    };

    Mesh* I = new Mesh(name);

    std::vector<unsigned int> indices =
    {
        0, 2, 1,
        0, 3, 2
    };

    I->SetDrawMode(GL_TRIANGLES);
    I->InitFromData(vertices, indices);
    return I;
}
Mesh* tema1_object2D::CreateLetterG(
    const std::string& name,
    glm::vec3 corner
)
{
    glm::vec3 color = glm::vec3(1, 1, 1);
    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(0, 5, 0), color),
        VertexFormat(corner + glm::vec3(0, 35, 0), color),
        VertexFormat(corner + glm::vec3(0, 40, 0), color),
        VertexFormat(corner + glm::vec3(5, 40, 0), color),
        VertexFormat(corner + glm::vec3(20, 40, 0), color),
        VertexFormat(corner + glm::vec3(20, 35, 0), color),
        VertexFormat(corner + glm::vec3(5, 0, 0), color),
        VertexFormat(corner + glm::vec3(15, 0, 0), color),
        VertexFormat(corner + glm::vec3(20, 0, 0), color),
        VertexFormat(corner + glm::vec3(20, 5, 0), color),
        VertexFormat(corner + glm::vec3(20, 17.5f, 0), color),
        VertexFormat(corner + glm::vec3(20, 22.5f, 0), color),
        VertexFormat(corner + glm::vec3(15, 22.5f, 0), color),
        VertexFormat(corner + glm::vec3(10, 22.5f, 0), color),
        VertexFormat(corner + glm::vec3(10, 17.5f, 0), color),
    };

    Mesh* G = new Mesh(name);

    std::vector<unsigned int> indices =
    {
        0, 4, 3,
        0, 7, 4,
        2, 6, 5,
        2, 5, 3,
        0, 9, 10,
        0, 10, 1,
        8, 9, 12,
        8, 12, 13,
        15, 11, 12,
        15, 12, 14
    };

    G->SetDrawMode(GL_TRIANGLES);
    G->InitFromData(vertices, indices);
    return G;
}
Mesh* tema1_object2D::CreateLetterH(
    const std::string& name,
    glm::vec3 corner
)
{
    glm::vec3 color = glm::vec3(1, 1, 1);
    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(0, 17.5f, 0), color),
        VertexFormat(corner + glm::vec3(0, 22.5f, 0), color),
        VertexFormat(corner + glm::vec3(0, 40, 0), color),
        VertexFormat(corner + glm::vec3(5, 40, 0), color),
        VertexFormat(corner + glm::vec3(15, 40, 0), color),
        VertexFormat(corner + glm::vec3(20, 40, 0), color),
        VertexFormat(corner + glm::vec3(20, 22.5f, 0), color),
        VertexFormat(corner + glm::vec3(20, 17.5f, 0), color),
        VertexFormat(corner + glm::vec3(20, 0, 0), color),
        VertexFormat(corner + glm::vec3(15, 0, 0), color),
        VertexFormat(corner + glm::vec3(5, 0, 0), color),

    };

    Mesh* H = new Mesh(name);

    std::vector<unsigned int> indices =
    {
        0, 11, 4,
        0, 4, 3,
        1, 8, 7,
        1, 7, 2,
        10, 9, 6,
        10, 6, 5
    };

    H->SetDrawMode(GL_TRIANGLES);
    H->InitFromData(vertices, indices);
    return H;
}
Mesh* tema1_object2D::CreateRectangle(const std::string& name, glm::vec3 corner, float width, float height)
{
    glm::vec3 color = glm::vec3(1, 1, 1);

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(width, 0, 0), color),
        VertexFormat(corner + glm::vec3(width, height, 0), color),
        VertexFormat(corner + glm::vec3(0, height, 0), color)
    };

    Mesh* Rectangle = new Mesh(name);

    std::vector<unsigned int> indices =
    {
        0, 1, 2,
        0, 2, 3
    };

    Rectangle->SetDrawMode(GL_TRIANGLES);
    Rectangle->InitFromData(vertices, indices);
    return Rectangle;
}

Mesh* tema1_object2D::CreateSegmentVertical(const std::string& name)
{
    return tema1_object2D::CreateRectangle(name, glm::vec3(0, 0, 0), 5, 20);
}

Mesh* tema1_object2D::CreateSegmentHorizontal(const std::string& name)
{
    return tema1_object2D::CreateRectangle(name, glm::vec3(0, 0, 0), 20, 5);
}

