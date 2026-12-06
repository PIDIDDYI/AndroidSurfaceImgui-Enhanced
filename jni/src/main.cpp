
#include "imgui.h"
#include "imgui_impl_android.h"
#include "imgui_impl_opengl3.h"
#include <android/log.h>
#include <EGL/egl.h>
#include <GLES3/gl3.h>

#define LOG_TAG "VibeCoded"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

// Глобальные состояния вкладок
static int g_ActiveTab = 0;
static const char* g_TabNames[] = { "Tab 1", "Tab 2", "Tab 3" };
static const int g_TabCount = 3;

// --- Стиль Liquid Glass ---
void ApplyLiquidGlassStyle() {
    ImGuiStyle& style = ImGui::GetStyle();
    
    // Скругления — ключ к «стеклянному» виду
    style.WindowRounding    = 16.0f;
    style.ChildRounding     = 12.0f;
    style.FrameRounding     = 10.0f;
    style.PopupRounding     = 12.0f;
    style.ScrollbarRounding = 10.0f;
    style.GrabRounding      = 8.0f;
    style.TabRounding       = 10.0f;
    
    // Отступы
    style.WindowPadding     = ImVec2(16, 16);
    style.FramePadding      = ImVec2(12, 8);
    style.ItemSpacing       = ImVec2(10, 10);
    
    // Прозрачность фона — «стекло»
    ImVec4* colors = style.Colors;
    colors[ImGuiCol_WindowBg]       = ImVec4(0.10f, 0.10f, 0.14f, 0.72f); // полупрозрачный тёмный
    colors[ImGuiCol_ChildBg]        = ImVec4(0.12f, 0.12f, 0.16f, 0.60f);
    colors[ImGuiCol_PopupBg]        = ImVec4(0.10f, 0.10f, 0.14f, 0.80f);
    colors[ImGuiCol_Border]         = ImVec4(1.00f, 1.00f, 1.00f, 0.12f); // тонкая светлая рамка
    colors[ImGuiCol_FrameBg]        = ImVec4(1.00f, 1.00f, 1.00f, 0.06f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(1.00f, 1.00f, 1.00f, 0.12f);
    colors[ImGuiCol_FrameBgActive]  = ImVec4(1.00f, 1.00f, 1.00f, 0.18f);
    
    // Вкладки — активная светится
    colors[ImGuiCol_Tab]            = ImVec4(1.00f, 1.00f, 1.00f, 0.06f);
    colors[ImGuiCol_TabHovered]     = ImVec4(0.60f, 0.80f, 1.00f, 0.25f);
    colors[ImGuiCol_TabActive]      = ImVec4(0.60f, 0.80f, 1.00f, 0.35f);
    colors[ImGuiCol_TabUnfocused]   = ImVec4(1.00f, 1.00f, 1.00f, 0.04f);
    
    // Текст
    colors[ImGuiCol_Text]           = ImVec4(0.95f, 0.95f, 1.00f, 1.00f);
    colors[ImGuiCol_TextDisabled]   = ImVec4(0.60f, 0.60f, 0.70f, 0.80f);
}

// --- Рисуем меню ---
void DrawMenu() {
    // Горизонтальное окно: без заголовка, фиксированное положение, авто-размер
    ImGui::SetNextWindowPos(ImVec2(50, 100), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(520, 300), ImGuiCond_FirstUseEver);
    
    ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoCollapse;
    
    if (ImGui::Begin("VibeCodedMenu", nullptr, flags)) {
        
        // Заголовок слева сверху
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.70f, 0.85f, 1.00f, 1.00f));
        ImGui::TextUnformatted("VibeCoded");
        ImGui::PopStyleColor();
        
        ImGui::SameLine();
        ImGui::TextDisabled("|");
        ImGui::SameLine();
        
        // Горизонтальные вкладки
        for (int i = 0; i < g_TabCount; i++) {
            if (i > 0) ImGui::SameLine();
            if (ImGui::Selectable(g_TabNames[i], g_ActiveTab == i, 0, ImVec2(100, 28))) {
                g_ActiveTab = i;
            }
        }
        
        ImGui::Separator();
        ImGui::Spacing();
        
        // Контент вкладки (пока пусто)
        ImGui::BeginChild("ContentArea", ImVec2(0, 0), true);
        switch (g_ActiveTab) {
            case 0: ImGui::TextDisabled("Tab 1 content..."); break;
            case 1: ImGui::TextDisabled("Tab 2 content..."); break;
            case 2: ImGui::TextDisabled("Tab 3 content..."); break;
        }
        ImGui::EndChild();
    }
    ImGui::End();
}
