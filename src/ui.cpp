#include "ui.h"
#include "imgui.h"
#include "implot.h"

static void DrawCoinTab(const CoinData& coin) {
    if (!coin.loaded) {
        ImGui::TextDisabled("Loading data...");
        return;
    }

    ImGui::TextWrapped("%s", coin.description.c_str());
    ImGui::Spacing();

    ImGui::Text("Price: $%.2f", coin.price);
    ImGui::SameLine();
    ImVec4 color = coin.change24h >= 0 ? ImVec4(0.2f, 0.9f, 0.3f, 1.0f)
                                        : ImVec4(0.9f, 0.2f, 0.2f, 1.0f);
    ImGui::TextColored(color, "(%.2f%% 24h)", coin.change24h);

    ImGui::Separator();

    if (ImPlot::BeginPlot("Price Chart", ImVec2(-1, 250))) {
    ImPlot::SetupAxes("Time", "Price ($)");
    ImPlot::SetupAxisScale(ImAxis_X1, ImPlotScale_Time); // вместо ImPlotAxisFlags_Time

    ImPlotSpec spec;
    spec.FillAlpha = 0.25f;
    spec.Flags = ImPlotLineFlags_Shaded; // одна функция рисует и линию, и заливку

    ImPlot::PlotLine(coin.name.c_str(), coin.chartX.data(), coin.chartY.data(),
                      (int)coin.chartX.size(), spec);

    ImPlot::EndPlot();
    }
}

void DrawApp(AppState& state) {
    // берём копию данных под коротким lock, чтобы не держать мьютекс на время отрисовки
    CoinData btcSnapshot, ethSnapshot;
    {
        std::lock_guard<std::mutex> lock(state.mutex);
        btcSnapshot = state.btc;
        ethSnapshot = state.eth;
    }

    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.08f, 0.08f, 0.10f, 1.0f));
    ImGui::SetNextWindowSize(ImVec2(600, 550), ImGuiCond_FirstUseEver);
    ImGui::Begin("Crypto Tracker");

    if (ImGui::BeginTabBar("CoinsTabBar")) {
        if (ImGui::BeginTabItem("BTC")) {
            DrawCoinTab(btcSnapshot);
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("ETH")) {
            DrawCoinTab(ethSnapshot);
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }

    ImGui::End();
    ImGui::PopStyleColor();
}
