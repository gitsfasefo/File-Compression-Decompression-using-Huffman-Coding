// ============================================================
// Main Program (Simple Windows GUI) - Connects All 5 Modules
//   Marwan (Student 1): HuffmanNode.h, HuffmanTree.h, HuffmanTree.cpp
//   Fady   (Student 2): FrequencyCounter.h, FrequencyCounter.cpp
//   Maryam (Student 3): Compressor.h, Compressor.cpp
//   Salma  (Student 4): Decompressor.h, Decompressor.cpp
//   Seif   (Student 5): FileManager.h, FileManager.cpp
// ============================================================
#include <windows.h>
#include <commdlg.h>

#include <iostream>
#include <sstream>
#include <string>

#include "FileManager.h"
#include "FrequencyCounter.h"
#include "HuffmanTree.h"
#include "Compressor.h"
#include "Decompressor.h"

using namespace std;

// Button IDs
#define BTN_BROWSE_IN   1
#define BTN_BROWSE_OUT  2
#define BTN_COMPRESS    3
#define BTN_DECOMPRESS  4
#define BTN_SHOW_CODES  5

// Handles to the 3 text boxes on our window
HWND inputBox;
HWND outputBox;
HWND resultBox;

// Reads the text currently typed inside a text box
string readBox(HWND box) {
    char text[512] = "";
    GetWindowTextA(box, text, 512);
    return stripQuotes(string(text));
}

// Prints text inside the big result box (converts '\n' to "\r\n" for Windows)
void showResult(string text) {
    string fixed = "";
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] == '\n') fixed += "\r\n";
        else                 fixed += text[i];
    }
    SetWindowTextA(resultBox, fixed.c_str());
}

// Opens Windows File Explorer to pick a file (isSave = false -> Open, true -> Save)
string pickFile(HWND hwnd, bool isSave) {
    char path[MAX_PATH] = "";
    OPENFILENAMEA dlg = { 0 };
    dlg.lStructSize = sizeof(dlg);
    dlg.hwndOwner   = hwnd;
    dlg.lpstrFilter = "All Files (*.*)\0*.*\0Text Files (*.txt)\0*.txt\0Huffman (*.huff)\0*.huff\0";
    dlg.lpstrFile   = path;
    dlg.nMaxFile    = MAX_PATH;

    if (isSave) {
        if (GetSaveFileNameA(&dlg)) return string(path);
    } else {
        if (GetOpenFileNameA(&dlg)) return string(path);
    }
    return "";
}

// Helper: displays frequency table & Huffman codes (Seif + Fady + Marwan)
void showCodesForFile(string path) {
    string content;
    if (!readFileBytes(path, content)) return;
    if (content.empty()) { cout << "The file is empty.\n"; return; }

    int freq[256];
    countFrequencies(content, freq);

    MinHeap pq;
    preparePriorityQueue(freq, pq);

    Node* root = buildHuffmanTree(pq);
    string codes[256];
    generateCodes(root, "", codes);

    printCodes(freq, codes);
    deleteTree(root);
}

// Handles window creation and button clicks
LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_CREATE) {
        // Labels + Input/Output text boxes + Browse buttons
        CreateWindowA("STATIC", "Input File:",  WS_CHILD | WS_VISIBLE, 20, 20, 80, 22, hwnd, 0, 0, 0);
        inputBox  = CreateWindowA("EDIT", "",   WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL, 105, 18, 370, 24, hwnd, 0, 0, 0);
        CreateWindowA("BUTTON", "Browse...",    WS_CHILD | WS_VISIBLE, 485, 18, 85, 24, hwnd, (HMENU)BTN_BROWSE_IN, 0, 0);

        CreateWindowA("STATIC", "Output File:", WS_CHILD | WS_VISIBLE, 20, 56, 80, 22, hwnd, 0, 0, 0);
        outputBox = CreateWindowA("EDIT", "",   WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL, 105, 54, 370, 24, hwnd, 0, 0, 0);
        CreateWindowA("BUTTON", "Save As...",   WS_CHILD | WS_VISIBLE, 485, 54, 85, 24, hwnd, (HMENU)BTN_BROWSE_OUT, 0, 0);

        // 3 Main Action Buttons
        CreateWindowA("BUTTON", "Compress",     WS_CHILD | WS_VISIBLE, 20,  96, 175, 34, hwnd, (HMENU)BTN_COMPRESS,   0, 0);
        CreateWindowA("BUTTON", "Decompress",   WS_CHILD | WS_VISIBLE, 208, 96, 175, 34, hwnd, (HMENU)BTN_DECOMPRESS, 0, 0);
        CreateWindowA("BUTTON", "Show Codes",   WS_CHILD | WS_VISIBLE, 395, 96, 175, 34, hwnd, (HMENU)BTN_SHOW_CODES, 0, 0);

        // Scrollable Result Box (fixed-width font so table columns line up neatly)
        resultBox = CreateWindowA("EDIT", "Click 'Browse...' to pick a file, then click Compress, Decompress, or Show Codes.",
                                  WS_CHILD | WS_VISIBLE | WS_BORDER | WS_VSCROLL | ES_MULTILINE | ES_READONLY,
                                  20, 145, 550, 250, hwnd, 0, 0, 0);
        SendMessageA(resultBox, WM_SETFONT, (WPARAM)GetStockObject(ANSI_FIXED_FONT), TRUE);
        return 0;
    }

    if (msg == WM_COMMAND) {
        int id = LOWORD(wParam);

        if (id == BTN_BROWSE_IN) {
            string path = pickFile(hwnd, false);
            if (!path.empty()) {
                SetWindowTextA(inputBox, path.c_str());
                // Auto-fill output box
                if (path.length() > 5 && path.substr(path.length() - 5) == ".huff") {
                    SetWindowTextA(outputBox, (path.substr(0, path.length() - 5) + "_restored.txt").c_str());
                } else {
                    SetWindowTextA(outputBox, (path + ".huff").c_str());
                }
            }
        }
        else if (id == BTN_BROWSE_OUT) {
            string path = pickFile(hwnd, true);
            if (!path.empty()) SetWindowTextA(outputBox, path.c_str());
        }
        else if (id == BTN_COMPRESS || id == BTN_DECOMPRESS || id == BTN_SHOW_CODES) {
            string inPath  = readBox(inputBox);
            string outPath = readBox(outputBox);

            if (inPath.empty()) {
                showResult("Please choose an Input File first.");
                return 0;
            }

            // Capture cout output from our 5 student modules and display it in resultBox
            ostringstream capture;
            streambuf* oldCout = cout.rdbuf(capture.rdbuf());

            if (id == BTN_COMPRESS)        compressFile(inPath, outPath);
            else if (id == BTN_DECOMPRESS) decompressFile(inPath, outPath);
            else                           showCodesForFile(inPath);

            cout.rdbuf(oldCout);
            showResult(capture.str());
        }
        return 0;
    }

    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

// Entry point for Windows GUI app
int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nCmdShow) {
    WNDCLASSA wc = { 0 };
    wc.lpfnWndProc   = WindowProc;
    wc.hInstance     = hInst;
    wc.hCursor       = LoadCursor(0, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = "HuffmanGUI";
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("HuffmanGUI", "Huffman Compression ",
                              WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
                              200, 150, 605, 450, 0, 0, hInst, 0);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessageA(&msg, 0, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}
