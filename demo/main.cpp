#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include "ImGizmo2D.h"

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "da demo", nullptr, nullptr);
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    gladLoadGL(glfwGetProcAddress);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    float camX = 0, camY = 0, zoom = 1.0f;
    float snapGrid = 0.0f;
    bool panning = false;
    ImVec2 panStart{};

    float translatePos[2] = {100, 100};
    float rectX = -200, rectY = -50, rectW = 120, rectH = 80;
    float circleX = 200, circleY = 0, circleR = 60;
    float rotateX = 0, rotateY = -200, rotateAngle = 45;
    float pointX = -300, pointY = 150;
    float lineX1 = -100, lineY1 = 200, lineX2 = 100, lineY2 = 250;
    float scaleX = -200, scaleY = -200, scaleSX = 1.0f, scaleSY = 1.0f;
    float poly[] = {300, -100, 350, -50, 380, -120, 320, -160, 280, -130};
    int polyCount = 5;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        int winW, winH;
        glfwGetFramebufferSize(window, &winW, &winH);

        ImGui::SetNextWindowPos({0, 0});
        ImGui::SetNextWindowSize({(float)winW, (float)winH});
        ImGui::Begin("##canvas", nullptr,
            ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar |
            ImGuiWindowFlags_NoBringToFrontOnFocus);

        ImVec2 canvasPos = ImGui::GetCursorScreenPos();
        ImVec2 canvasSize = ImGui::GetContentRegionAvail();

        ImGui::InvisibleButton("##canvasbtn", canvasSize,
            ImGuiButtonFlags_MouseButtonLeft | ImGuiButtonFlags_MouseButtonRight | ImGuiButtonFlags_MouseButtonMiddle);

        if (ImGui::IsItemHovered() && !ImGizmo2D::IsHovered()) {
            float scroll = ImGui::GetIO().MouseWheel;
            if (scroll != 0) {
                float factor = scroll > 0 ? 1.1f : 0.9f;
                zoom *= factor;
                if (zoom < 0.1f) zoom = 0.1f;
                if (zoom > 10.0f) zoom = 10.0f;
            }

            if (ImGui::IsMouseClicked(2) || ImGui::IsMouseClicked(1)) {
                panning = true;
                panStart = ImGui::GetMousePos();
            }
        }

        if (panning) {
            if (ImGui::IsMouseDown(2) || ImGui::IsMouseDown(1)) {
                ImVec2 mouse = ImGui::GetMousePos();
                camX -= (mouse.x - panStart.x) / zoom;
                camY -= (mouse.y - panStart.y) / zoom;
                panStart = mouse;
            } else {
                panning = false;
            }
        }

        ImDrawList* dl = ImGui::GetWindowDrawList();

        float gridStep = 64.0f * zoom;
        float offX = fmodf(-camX * zoom + canvasSize.x * 0.5f + canvasPos.x, gridStep);
        float offY = fmodf(-camY * zoom + canvasSize.y * 0.5f + canvasPos.y, gridStep);
        for (float x = offX - gridStep; x < canvasPos.x + canvasSize.x + gridStep; x += gridStep)
            dl->AddLine({x, canvasPos.y}, {x, canvasPos.y + canvasSize.y}, IM_COL32(60, 60, 60, 255));
        for (float y = offY - gridStep; y < canvasPos.y + canvasSize.y + gridStep; y += gridStep)
            dl->AddLine({canvasPos.x, y}, {canvasPos.x + canvasSize.x, y}, IM_COL32(60, 60, 60, 255));

        ImVec2 origin = ImGizmo2D::WorldToScreen(0, 0);
        dl->AddLine({origin.x - 20, origin.y}, {origin.x + 20, origin.y}, IM_COL32(255, 255, 255, 100), 1);
        dl->AddLine({origin.x, origin.y - 20}, {origin.x, origin.y + 20}, IM_COL32(255, 255, 255, 100), 1);

        ImGizmo2D::SetDrawList(dl);
        ImGizmo2D::SetViewRect(canvasPos, canvasSize);
        ImGizmo2D::SetViewTransform(camX, camY, zoom);
        ImGizmo2D::SetSnapGrid(snapGrid);
        ImGizmo2D::BeginFrame();

        ImGizmo2D::Translate("player", &translatePos[0], &translatePos[1]);
        ImGizmo2D::Rect("hitbox", &rectX, &rectY, &rectW, &rectH);
        ImGizmo2D::Circle("range", &circleX, &circleY, &circleR);
        ImGizmo2D::Rotate("turret", &rotateX, &rotateY, &rotateAngle);
        ImGizmo2D::Point("waypoint", &pointX, &pointY);
        ImGizmo2D::Line("wall", &lineX1, &lineY1, &lineX2, &lineY2);
        ImGizmo2D::Scale("sprite", &scaleX, &scaleY, &scaleSX, &scaleSY);
        ImGizmo2D::Polygon("zone", poly, polyCount);

        auto drawLabel = [&](const char* text, float wx, float wy) {
            ImVec2 sp = ImGizmo2D::WorldToScreen(wx, wy);
            dl->AddText({sp.x + 10, sp.y - 20}, IM_COL32(220, 220, 220, 255), text);
        };

        drawLabel("Translate", translatePos[0], translatePos[1]);
        drawLabel("Rect", rectX, rectY);
        drawLabel("Circle", circleX, circleY);
        drawLabel("Rotate", rotateX, rotateY);
        drawLabel("Point", pointX, pointY);
        drawLabel("Line", lineX1, lineY1);
        drawLabel("Scale", scaleX, scaleY);
        drawLabel("Polygon", poly[0], poly[1]);

        ImGui::End();

        ImGui::SetNextWindowPos({10, 10}, ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize({260, 200}, ImGuiCond_FirstUseEver);
        ImGui::Begin("ImGizmo2D");
        ImGui::Text("Camera: %.0f, %.0f", camX, camY);
        ImGui::SliderFloat("Zoom", &zoom, 0.1f, 5.0f);
        ImGui::SliderFloat("Snap", &snapGrid, 0, 32);
        ImGui::Separator();
        ImGui::Text("Pan: Right/Middle drag");
        ImGui::Text("Zoom: Scroll wheel");
        ImGui::Separator();
        if (ImGizmo2D::IsActive())
            ImGui::Text("Active: %s", ImGizmo2D::GetActiveId());
        else if (ImGizmo2D::IsHovered())
            ImGui::Text("Hovered: %s", ImGizmo2D::GetHoveredId());
        else
            ImGui::Text("Idle");
        ImGui::End();

        ImGui::Render();
        glViewport(0, 0, winW, winH);
        glClearColor(0.1f, 0.1f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
