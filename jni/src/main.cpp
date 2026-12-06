#include "imgui.h"
#include "imgui_impl_android.h"
#include "imgui_impl_opengl3.h"
#include <android/log.h>
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <android/native_window.h>
#include <unistd.h>
#include <pthread.h>
#include <dlfcn.h>
#include <sys/mman.h>
#include <iostream>
#include <thread>

// --- Подключаем заголовки для Surface ---
// В реальном проекте они лежат в jni/src, но для сборки в один файл
// мы используем dlopen, чтобы не тянуть кучу зависимостей
// (Внимание: для реальной сборки нужен исходник AndroidSurfaceImgui-Enhanced)

#define LOG_TAG "VibeCoded"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

static int g_ActiveTab = 0;
static const char* g_TabNames[] = { "Tab 1", "Tab 2", "Tab 3" };
static bool g_Running = true;

// --- Стиль Liquid Glass ---
void ApplyLiquidGlassStyle() {
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding    = 16.0f;
    style.ChildRounding     = 12.0f;
    style.FrameRounding     = 10.0f;
    style.PopupRounding     = 12.0f;
    style.ScrollbarRounding = 10.0f;
    style.GrabRounding      = 8.0f;
    style.TabRounding       = 10.0f;
    style.WindowPadding     = ImVec2(16, 16);
    style.FramePadding      = ImVec2(12, 8);
    style.ItemSpacing       = ImVec2(10, 10);
    
    ImVec4* colors = style.Colors;
    colors[ImGuiCol_WindowBg]       = ImVec4(0.10f, 0.10f, 0.14f, 0.72f);
    colors[ImGuiCol_ChildBg]        = ImVec4(0.12f, 0.12f, 0.16f, 0.60f);
    colors[ImGuiCol_PopupBg]        = ImVec4(0.10f, 0.10f, 0.14f, 0.80f);
    colors[ImGuiCol_Border]         = ImVec4(1.00f, 1.00f, 1.00f, 0.12f);
    colors[ImGuiCol_FrameBg]        = ImVec4(1.00f, 1.00f, 1.00f, 0.06f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(1.00f, 1.00f, 1.00f, 0.12f);
    colors[ImGuiCol_FrameBgActive]  = ImVec4(1.00f, 1.00f, 1.00f, 0.18f);
    colors[ImGuiCol_Tab]            = ImVec4(1.00f, 1.00f, 1.00f, 0.06f);
    colors[ImGuiCol_TabHovered]     = ImVec4(0.60f, 0.80f, 1.00f, 0.25f);
    colors[ImGuiCol_TabSelected]    = ImVec4(0.60f, 0.80f, 1.00f, 0.35f);
    colors[ImGuiCol_TabDimmed]      = ImVec4(1.00f, 1.00f, 1.00f, 0.04f);
    colors[ImGuiCol_Text]           = ImVec4(0.95f, 0.95f, 1.00f, 1.00f);
    colors[ImGuiCol_TextDisabled]   = ImVec4(0.60f, 0.60f, 0.70f, 0.80f);
}

// --- Рисуем меню ---
void DrawMenu() {
    ImGui::SetNextWindowPos(ImVec2(50, 100), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(520, 300), ImGuiCond_FirstUseEver);
    
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoCollapse;
    
    if (ImGui::Begin("VibeCodedMenu", nullptr, flags)) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.70f, 0.85f, 1.00f, 1.00f));
        ImGui::TextUnformatted("VibeCoded");
        ImGui::PopStyleColor();
        ImGui::SameLine();
        ImGui::TextDisabled("|");
        ImGui::SameLine();
        
        for (int i = 0; i < 3; i++) {
            if (i > 0) ImGui::SameLine();
            if (ImGui::Selectable(g_TabNames[i], g_ActiveTab == i, 0, ImVec2(100, 28))) {
                g_ActiveTab = i;
            }
        }
        
        ImGui::Separator();
        ImGui::Spacing();
        
        ImGui::BeginChild("ContentArea", ImVec2(0, 0), true);
        ImGui::TextDisabled("Tab %d content...", g_ActiveTab + 1);
        ImGui::EndChild();
    }
    ImGui::End();
}

// --- Точка входа (Пока заглушка, так как Surface нужно инициализировать отдельно) ---
int main() {
    LOGI("VibeCoded UI with ImGui started!");
    
    // В реальном проекте AFan4724 здесь создается Surface
    // Пока мы просто висим в памяти, чтобы ты мог проверить, что процесс не падает
    while (g_Running) {
        sleep(1);
    }
    return 0;
}
