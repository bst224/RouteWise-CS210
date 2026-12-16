#pragma once

#include "imgui.h"

#include <fstream>
#include <string>
#include <vector>

// Colors, fonts and small reusable pieces for the window.

// Turns a color like 0x5B9DFF into the format ImGui uses.
ImVec4 rgb(int hex) {
    return ImVec4(((hex >> 16) & 255) / 255.0f, ((hex >> 8) & 255) / 255.0f, (hex & 255) / 255.0f, 1.0f);
}

const ImVec4 WINDOW_COLOR = rgb(0x1E2023);
const ImVec4 BOX_COLOR = rgb(0x2A2D31);
const ImVec4 HOVER_COLOR = rgb(0x363A40);
const ImVec4 LINE_COLOR = rgb(0x454B53);
const ImVec4 ROAD_COLOR = rgb(0x69727D);
const ImVec4 TEXT_COLOR = rgb(0xECEFF2);
const ImVec4 DIM_COLOR = rgb(0xA3ADB8);
const ImVec4 BLUE = rgb(0x5B9DFF);
const ImVec4 DARK_BLUE = rgb(0x1B3355);
const ImVec4 STOP_BLUE = rgb(0x1F6FEB);
const ImVec4 GREEN = rgb(0x5FD08B);
const ImVec4 DARK_GREEN = rgb(0x17382A);
const ImVec4 STOP_GREEN = rgb(0x1A7F45);
const ImVec4 RED = rgb(0xFF8F86);
const ImVec4 DARK_RED = rgb(0x472220);
const ImVec4 ORANGE = rgb(0xFFA35C);
const ImVec4 WHITE = rgb(0xFFFFFF);

const float TEXT_SIZE = 18.0f;

ImFont* boldFont = nullptr;   // set by setupStyle

// Sets the fonts, colors and spacing. Called once, when the window opens.
// scale is the Windows display scale: 1.0 is 100%, 1.5 is 150%.
void setupStyle(float scale) {
    ImGuiIO& io = ImGui::GetIO();
    const char* regular = "C:/Windows/Fonts/segoeui.ttf";
    const char* bold = "C:/Windows/Fonts/segoeuib.ttf";
    if (std::ifstream(regular).good() && std::ifstream(bold).good()) {
        io.Fonts->AddFontFromFileTTF(regular);
        boldFont = io.Fonts->AddFontFromFileTTF(bold);
    } else {
        boldFont = io.Fonts->AddFontDefaultVector();   // not on Windows: use ImGui's own font
    }

    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowPadding = ImVec2(16, 12);
    style.FramePadding = ImVec2(12, 6);
    style.ItemSpacing = ImVec2(10, 8);
    style.CellPadding = ImVec2(8, 5);
    style.FrameRounding = 6;
    style.ChildRounding = 8;
    style.PopupRounding = 6;
    style.GrabRounding = 6;
    style.FrameBorderSize = 1;
    style.WindowBorderSize = 0;
    style.ScaleAllSizes(scale);
    style.FontSizeBase = TEXT_SIZE;
    style.FontScaleDpi = scale;

    style.Colors[ImGuiCol_WindowBg] = WINDOW_COLOR;
    style.Colors[ImGuiCol_ChildBg] = WINDOW_COLOR;
    style.Colors[ImGuiCol_PopupBg] = BOX_COLOR;
    style.Colors[ImGuiCol_Text] = TEXT_COLOR;
    style.Colors[ImGuiCol_TextDisabled] = DIM_COLOR;
    style.Colors[ImGuiCol_Border] = LINE_COLOR;
    style.Colors[ImGuiCol_Separator] = LINE_COLOR;
    style.Colors[ImGuiCol_FrameBg] = WINDOW_COLOR;
    style.Colors[ImGuiCol_FrameBgHovered] = HOVER_COLOR;
    style.Colors[ImGuiCol_FrameBgActive] = HOVER_COLOR;
    style.Colors[ImGuiCol_Button] = WINDOW_COLOR;
    style.Colors[ImGuiCol_ButtonHovered] = HOVER_COLOR;
    style.Colors[ImGuiCol_ButtonActive] = LINE_COLOR;
    style.Colors[ImGuiCol_Header] = DARK_BLUE;
    style.Colors[ImGuiCol_HeaderHovered] = HOVER_COLOR;
    style.Colors[ImGuiCol_HeaderActive] = HOVER_COLOR;
    style.Colors[ImGuiCol_TableHeaderBg] = WINDOW_COLOR;
    style.Colors[ImGuiCol_TableBorderLight] = LINE_COLOR;
    style.Colors[ImGuiCol_PlotHistogram] = STOP_GREEN;   // the progress bar
}

// One letter's height. Sizes are based on it, so everything grows with the text.
float em() {
    return ImGui::GetFontSize();
}

void text(const std::string& words) {
    ImGui::TextUnformatted(words.c_str());
}

void colorText(const ImVec4& color, const std::string& words) {
    ImGui::PushStyleColor(ImGuiCol_Text, color);
    text(words);
    ImGui::PopStyleColor();
}

// Long text that goes to the next line when it runs out of room.
void wrappedText(const ImVec4& color, const std::string& words) {
    ImGui::PushTextWrapPos(0);
    colorText(color, words);
    ImGui::PopTextWrapPos();
}

// Bold text. size 1 is normal, 1.5 is one and a half times bigger.
void boldText(const std::string& words, float size = 1) {
    ImGui::PushFont(boldFont, TEXT_SIZE * size);
    text(words);
    ImGui::PopFont();
}

// A button with a blue border, for the main action on a page.
bool mainButton(const char* label) {
    ImGui::PushStyleColor(ImGuiCol_Border, BLUE);
    ImGui::PushStyleColor(ImGuiCol_Text, BLUE);
    bool clicked = ImGui::Button(label);
    ImGui::PopStyleColor(2);
    return clicked;
}

// Small colored label, like "Delivered" or "Late".
void badge(const std::string& words, const ImVec4& background, const ImVec4& color) {
    ImVec2 size = ImGui::CalcTextSize(words.c_str());
    ImVec2 start = ImGui::GetCursorScreenPos();
    float space = em() * 0.4f;
    ImGui::GetWindowDrawList()->AddRectFilled(start, ImVec2(start.x + size.x + space * 2, start.y + size.y),
                                              ImGui::GetColorU32(background), em() * 0.3f);
    ImGui::GetWindowDrawList()->AddText(ImVec2(start.x + space, start.y), ImGui::GetColorU32(color), words.c_str());
    ImGui::Dummy(ImVec2(size.x + space * 2, size.y));
}

// A gray box that is as tall as what's inside. Always call endBox() after it.
void beginBox(const char* name, const ImVec4& color = BOX_COLOR) {
    ImGui::PushStyleColor(ImGuiCol_ChildBg, color);
    ImGui::BeginChild(name, ImVec2(0, 0), ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_AlwaysUseWindowPadding);
}

void endBox() {
    ImGui::EndChild();
    ImGui::PopStyleColor();
}

// Puts a small label above the next input or button. Always call endField() after it.
// A blank label keeps a button level with the boxes next to it.
void beginField(const char* label, float width = 0) {
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(ImGui::GetStyle().ItemSpacing.x, 0));
    ImGui::BeginGroup();
    ImGui::AlignTextToFramePadding();   // so every label in the row is at the same height
    colorText(DIM_COLOR, label);
    if (width > 0) {
        ImGui::SetNextItemWidth(width);
    }
}

void endField() {
    ImGui::PopStyleVar();
    ImGui::EndGroup();
}

// A dropdown list. Returns true when the user picks something.
bool dropdown(const char* name, int& picked, const std::vector<std::string>& choices) {
    bool changed = false;
    if (ImGui::BeginCombo(name, choices[picked].c_str())) {
        for (int i = 0; i < static_cast<int>(choices.size()); i++) {
            if (ImGui::Selectable(choices[i].c_str(), i == picked)) {
                picked = i;
                changed = true;
            }
        }
        ImGui::EndCombo();
    }
    return changed;
}
