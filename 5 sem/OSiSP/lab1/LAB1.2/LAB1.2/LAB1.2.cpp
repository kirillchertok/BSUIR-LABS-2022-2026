// LAB1.2.cpp : Определяет точку входа для приложения.
//
#include <windows.h>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <algorithm>
#include <commdlg.h>

struct Task {
    int hour;
    int minute;
    std::string executable;
    std::vector<std::string> parameters;
    std::string status = "Pending";
};

HWND hMainWnd;
std::vector<Task> tasks;

std::string convertTime(unsigned short time) {
    std::string converted = std::to_string(time);
    return time < 10 ? ("0" + converted) : converted;
}

void sortByTime(std::vector<Task>& tasks) {
    std::sort(tasks.begin(), tasks.end(), [](const Task& a, const Task& b) {
        if (a.hour == b.hour) {
            return a.minute < b.minute;
        }
        return a.hour < b.hour;
        });
}

std::string openFileDialog() {
    OPENFILENAMEA ofn;
    char filename[MAX_PATH] = "";
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = NULL;
    ofn.lpstrFilter = "Config Files\0*.txt\0";
    ofn.lpstrFile = filename;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
    ofn.lpstrDefExt = "txt";

    if (GetOpenFileNameA(&ofn)) {
        return std::string(filename);
    }
    else {
        return "";
    }
}

void writeLog(const std::string& message) {
    std::ofstream logFile("cron_log.txt", std::ios_base::app);
    if (logFile.is_open()) {
        SYSTEMTIME time;
        GetLocalTime(&time);
        logFile << "[" << convertTime(time.wHour) << ":" << convertTime(time.wMinute) << ":" << convertTime(time.wSecond) << "] " << message << "\n";
        logFile.close();
    }
}

std::vector<Task> readConfig(const std::string& filename) {
    std::vector<Task> tasks;
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла конфигурации: " << filename << "\n";
        writeLog("Ошибка открытия файла конфигурации: " + filename);
        return tasks;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        Task task;
        char colon;
        iss >> task.hour >> colon >> task.minute;
        std::string buffer;
        iss >> std::quoted(buffer);
        task.executable = buffer;

        buffer.clear();
        while (iss >> std::quoted(buffer)) {
            task.parameters.push_back(buffer);
        }

        SYSTEMTIME currentTime;
        GetLocalTime(&currentTime);
        if (currentTime.wHour > task.hour || (currentTime.wHour == task.hour && currentTime.wMinute < task.minute)) {
            tasks.push_back(task);
        }
        else {
            task.status = "Completed";
            tasks.push_back(task);
        }
    }

    file.close();
    writeLog("Задачи успешно загружены");
    return tasks;
}

bool isTimeToRun(const SYSTEMTIME& currentTime, const Task& task) {
    return (currentTime.wHour == task.hour && currentTime.wMinute == task.minute);
}

void runTask(Task& task) {
    STARTUPINFOA si = { sizeof(si) };
    PROCESS_INFORMATION pi;
    std::string commandLine = task.executable;

    for (const auto& param : task.parameters) {
        commandLine += " \"" + param + "\"";
    }

    char* cmd = new char[commandLine.size() + 1];
    strcpy(cmd, commandLine.c_str());

    std::string startProcessStr = "Выполняется задача: " + task.executable + (task.parameters.empty() ? " без параметров " : " с пареметрами: ");
    for (const auto& param : task.parameters) {
        startProcessStr += param;
    }

    writeLog(startProcessStr);

    task.status = "Running";
    InvalidateRect(hMainWnd, NULL, TRUE);

    if (!CreateProcessA(NULL, cmd, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
        DWORD error = GetLastError();
        std::cerr << "Неудалось начать процесс: " << task.executable << " с ошибкой " << error << std::endl;
        writeLog("Неудалось начать процесс: " + task.executable + " с ошибкой " + std::to_string(error));
        task.status = "Failed";
        delete[] cmd;
        InvalidateRect(hMainWnd, NULL, TRUE);
        return;
    }

    WaitForSingleObject(pi.hProcess, INFINITE);

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    writeLog("Задание выполнено успешно: " + task.executable);
    task.status = "Completed";
    InvalidateRect(hMainWnd, NULL, TRUE);

    delete[] cmd;
}

void UpdateWindowContent(HDC hdc) {
    RECT rect;
    GetClientRect(hMainWnd, &rect);

    std::string text = "Расписание задач:\n\n";

    for (const auto& task : tasks) {
        text += "Задача: " + task.executable + " в " + convertTime(task.hour) + ":" + convertTime(task.minute);
        text += " - Статус: " + task.status + "\n\n";
    }

    DrawTextA(hdc, text.c_str(), -1, &rect, DT_LEFT | DT_TOP);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        UpdateWindowContent(hdc);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int CreateMainWindow(HINSTANCE hInstance, int nCmdShow) {
    const char CLASS_NAME[] = "SchedulerWindow";

    WNDCLASSA wc = { };
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClassA(&wc);

    hMainWnd = CreateWindowExA(
        0,
        CLASS_NAME,
        "Scheduler Window",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 800, 500,
        NULL,
        NULL,
        hInstance,
        NULL
    );

    if (hMainWnd == NULL) {
        return 0;
    }

    ShowWindow(hMainWnd, nCmdShow);

    return 1;
}

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    std::string configPath = openFileDialog();

    if (configPath.empty()) {
        //std::cerr << "Не выбран файл. Выход." << std::endl;
        writeLog("Не выбран файл. Выход.");
        return 1;
    }

    //std::cout << "Чтение расписания из файла: " << configPath << "\n";
    tasks = readConfig(configPath);

    if (tasks.empty()) {
        //std::cerr << "Не выбран файл. Выход." << std::endl;
        writeLog("Не выбран файл или он пуст. Выход.");
        return 1;
    }

    sortByTime(tasks);

    const int task_count = tasks.size();
    int counter = 0;

    if (!CreateMainWindow(hInstance, nCmdShow)) {
        return 0;
    }
    int count = 0;
    for (const auto& task : tasks) {
        if (task.status == "Completed") {
            count++;
        }
    }

    if (count == tasks.size()) {
        writeLog("В выбранном файле все задачи выполнены");
        Sleep(5000);
        return 0;
    }

    MSG msg = { };
    writeLog("Расписание стартовало!");

    while (counter != task_count) {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) break;
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        else {
            SYSTEMTIME currentTime;
            GetLocalTime(&currentTime);

            for (auto& task : tasks) {
                if (task.status == "Pending" && isTimeToRun(currentTime, task)) {
                    //std::cout << "Running task: " << task.executable << "\n";
                    runTask(task);
                    ++counter;
                }
            }

            Sleep(1000);
        }
    }

    writeLog("Все задачи выполнены\n---------------\n");
    return 0;
}
