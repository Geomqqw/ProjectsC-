#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "implot.h"
#include <GLFW/glfw3.h>

#include "app_state.h"
#include "network.h"
#include "parser.h"
#include "ui.h"

#include <thread>
#include <chrono>
#include <atomic>

std::atomic<bool> g_running{true};

// pointer-to-member: указываем, в какое поле AppState (btc или eth) писать результат.
// Это позволяет не дублировать одну и ту же функцию для двух монет.
void UpdateCoin(AppState& state, CoinData AppState::*member, const std::string& id) {
    std::string infoUrl =
        "https://api.coingecko.com/api/v3/coins/" + id +
        "?localization=false&tickers=false&market_data=true&community_data=false&developer_data=false&sparkline=false";
    std::string infoJson = HttpGet(infoUrl);

    std::string chartUrl =
        "https://api.coingecko.com/api/v3/coins/" + id + "/market_chart?vs_currency=usd&days=7";
    std::string chartJson = HttpGet(chartUrl);

    CoinData updated;
    updated.id = id;
    ParseCoinInfo(infoJson, updated);
    ParseMarketChart(chartJson, updated);

    {
        std::lock_guard<std::mutex> lock(state.mutex);
        state.*member = updated; // применяем указатель-на-член
    }
}

void UpdateLoop(AppState& state) {
    while (g_running) {
        UpdateCoin(state, &AppState::btc, "bitcoin");
        UpdateCoin(state, &AppState::eth, "ethereum");
        std::this_thread::sleep_for(std::chrono::seconds(60)); // обновляем раз в минуту
    }
}

int main() {
    glfwInit();
    const char* glsl_version = "#version 130";
    GLFWwindow* window = glfwCreateWindow(800, 650, "Crypto Tracker", nullptr, nullptr);
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // vsync

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImPlot::CreateContext();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    AppState state;
    std::thread networkThread(UpdateLoop, std::ref(state));

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        DrawApp(state);

        ImGui::Render();
        int w, h;
        glfwGetFramebufferSize(window, &w, &h);
        glViewport(0, 0, w, h);
        glClearColor(0.05f, 0.05f, 0.07f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    g_running = false;
    networkThread.join(); // ждём, пока сетевой поток корректно завершится

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImPlot::DestroyContext();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
