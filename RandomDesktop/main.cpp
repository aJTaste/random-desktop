// random_desktop_icons.cpp
//
// Windowsのデスクトップアイコンをランダムな位置に配置するプログラム。
//
// 【重要】実行前に、デスクトップを右クリック →「表示」→
//   ・「アイコンの自動整列」のチェックを外す
//   ・「アイコンをグリッドに合わせる」のチェックを外す
// これをしないと、移動してもすぐグリッドに吸着して元に戻ってしまいます。
//
// 【ビルド方法】
// Visual Studio Community で「空のプロジェクト（C++, デスクトップアプリ）」を作成し、
// このファイルを追加してビルド・実行してください。
// 追加のライブラリリンクは不要です（commctrl.h はメッセージ定数の定義のみ使用）。

#include <windows.h>
#include <commctrl.h>
#include <random>
#include <iostream>

// デスクトップアイコンを管理している SysListView32 ウィンドウを探す
HWND GetDesktopListView()
{
    // 通常のケース: Progman -> SHELLDLL_DefView -> SysListView32
    HWND hProgman = FindWindowW(L"Progman", nullptr);
    HWND hDefView = FindWindowExW(hProgman, nullptr, L"SHELLDLL_DefView", nullptr);
    HWND hListView = nullptr;

    if (hDefView)
    {
        hListView = FindWindowExW(hDefView, nullptr, L"SysListView32", L"FolderView");
    }

    // 環境によっては SHELLDLL_DefView が WorkerW というウィンドウの下にぶら下がっていることがある
    // （壁紙の描画方式の違いによるもの）ので、その場合はこちらを探す
    if (!hListView)
    {
        HWND hWorkerW = nullptr;
        while ((hWorkerW = FindWindowExW(nullptr, hWorkerW, L"WorkerW", nullptr)) != nullptr)
        {
            hDefView = FindWindowExW(hWorkerW, nullptr, L"SHELLDLL_DefView", nullptr);
            if (hDefView)
            {
                hListView = FindWindowExW(hDefView, nullptr, L"SysListView32", L"FolderView");
                if (hListView) break;
            }
        }
    }

    return hListView;
}

int main()
{
    HWND hListView = GetDesktopListView();
    if (!hListView)
    {
        std::cerr << "デスクトップのアイコン一覧が見つかりませんでした。\n";
        return 1;
    }

    // アイコンの総数を取得（LVM_GETITEMCOUNT というメッセージを送って聞き出す）
    int itemCount = static_cast<int>(SendMessageW(hListView, LVM_GETITEMCOUNT, 0, 0));
    if (itemCount <= 0)
    {
        std::cerr << "アイコンが見つかりませんでした。\n";
        return 1;
    }

    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);

    // アイコン1個分の目安サイズを引いておき、画面端で見切れないようにする
    const int marginX = 80;
    const int marginY = 80;

    // C++の <random> は C の rand() より偏りが少なく、C#の System.Random に近い感覚で使えます
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distX(0, screenW - marginX);
    std::uniform_int_distribution<int> distY(0, screenH - marginY);

    for (int i = 0; i < itemCount; ++i)
    {
        int x = distX(gen);
        int y = distY(gen);

        // i番目のアイコンを座標(x, y)へ移動するメッセージを送る
        SendMessageW(hListView, LVM_SETITEMPOSITION, static_cast<WPARAM>(i), MAKELPARAM(x, y));
    }

    std::cout << itemCount << " 個のアイコンをランダム配置しました。\n";
    return 0;
}