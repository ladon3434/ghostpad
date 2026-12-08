#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace gp {

struct UiStrings {
    WORD lang;
    const wchar_t* showOverlay;
    const wchar_t* unlockPos;
    const wchar_t* profiles;
    const wchar_t* layers;
    const wchar_t* opacity;
    const wchar_t* autoSwitch;
    const wchar_t* hideUnmatched;
    const wchar_t* highlightKeys;
    const wchar_t* showKeyIds;
    const wchar_t* showSecondary;
    const wchar_t* reloadConfigs;
    const wchar_t* openFolder;
    const wchar_t* resetPosition;
    const wchar_t* autostart;
    const wchar_t* exit;
    const wchar_t* unlockHint;
};

inline constexpr UiStrings UI_STRINGS[] = {
    {
        LANG_ENGLISH,
        L"Show Overlay",
        L"Unlock Position (Move / Scale)",
        L"Profiles",
        L"Layers",
        L"Opacity",
        L"Auto-switch by Active App",
        L"Hide on Unmatched Apps",
        L"Highlight Pressed Keys",
        L"Show Key Numbers",
        L"Show Hypershift on Keys",
        L"Reload Configs",
        L"Open Profiles Folder",
        L"Reset Position & Scale",
        L"Start with Windows",
        L"Exit",
        L"Drag to move \u00B7 Scroll to resize \u00B7 Right-click to lock",
    },
    {
        LANG_RUSSIAN,
        L"Показать оверлей",
        L"Разблокировать позицию (двигать / масштаб)",
        L"Профили",
        L"Слои",
        L"Прозрачность",
        L"Автопереключение по окну",
        L"Скрывать в других программах",
        L"Подсветка нажатых клавиш",
        L"Показывать номера клавиш",
        L"Показывать Hypershift на клавишах",
        L"Перезагрузить конфиги",
        L"Открыть папку профилей",
        L"Сбросить позицию и масштаб",
        L"Запускать вместе с Windows",
        L"Выход",
        L"Тяните мышью \u00B7 Колесо — масштаб \u00B7 ПКМ — закрепить",
    },
    {
        LANG_UKRAINIAN,
        L"Показати оверлей",
        L"Розблокувати позицію (рухати / масштаб)",
        L"Профілі",
        L"Шари",
        L"Прозорість",
        L"Автоперемикання за вікном",
        L"Ховати в інших програмах",
        L"Підсвічування натиснутих клавіш",
        L"Показувати номери клавіш",
        L"Показувати Hypershift на клавішах",
        L"Перезавантажити конфіги",
        L"Відкрити теку профілів",
        L"Скинути позицію та масштаб",
        L"Запускати разом із Windows",
        L"Вихід",
        L"Тягніть мишею \u00B7 Колесо — масштаб \u00B7 ПКМ — закріпити",
    },
    {
        LANG_GERMAN,
        L"Overlay anzeigen",
        L"Position entsperren (Bewegen / Größe)",
        L"Profile",
        L"Ebenen",
        L"Deckkraft",
        L"Automatisch nach aktiver App wechseln",
        L"Bei anderen Apps ausblenden",
        L"Gedrückte Tasten hervorheben",
        L"Tastennummern anzeigen",
        L"Hypershift auf Tasten anzeigen",
        L"Konfigurationen neu laden",
        L"Profilordner öffnen",
        L"Position & Größe zurücksetzen",
        L"Mit Windows starten",
        L"Beenden",
        L"Ziehen zum Bewegen \u00B7 Scrollen für Größe \u00B7 Rechtsklick zum Sperren",
    },
    {
        LANG_FRENCH,
        L"Afficher l\u2019overlay",
        L"Déverrouiller la position (Déplacer / Taille)",
        L"Profils",
        L"Couches",
        L"Opacité",
        L"Bascule auto selon l\u2019application active",
        L"Masquer dans les autres applications",
        L"Surligner les touches pressées",
        L"Afficher les numéros de touches",
        L"Afficher Hypershift sur les touches",
        L"Recharger les configurations",
        L"Ouvrir le dossier des profils",
        L"Réinitialiser position et taille",
        L"Lancer au démarrage de Windows",
        L"Quitter",
        L"Glisser pour déplacer \u00B7 Molette pour zoomer \u00B7 Clic droit pour verrouiller",
    },
    {
        LANG_SPANISH,
        L"Mostrar superposición",
        L"Desbloquear posición (Mover / Escala)",
        L"Perfiles",
        L"Capas",
        L"Opacidad",
        L"Cambio automático según ventana activa",
        L"Ocultar en otras aplicaciones",
        L"Resaltar teclas pulsadas",
        L"Mostrar números de tecla",
        L"Mostrar Hypershift en las teclas",
        L"Recargar configuraciones",
        L"Abrir carpeta de perfiles",
        L"Restablecer posición y escala",
        L"Iniciar con Windows",
        L"Salir",
        L"Arrastra para mover \u00B7 Rueda para escalar \u00B7 Clic derecho para fijar",
    },
    {
        LANG_ITALIAN,
        L"Mostra overlay",
        L"Sblocca posizione (Sposta / Scala)",
        L"Profili",
        L"Livelli",
        L"Opacità",
        L"Cambio automatico per app attiva",
        L"Nascondi nelle altre app",
        L"Evidenzia tasti premuti",
        L"Mostra numeri dei tasti",
        L"Mostra Hypershift sui tasti",
        L"Ricarica configurazioni",
        L"Apri cartella profili",
        L"Ripristina posizione e scala",
        L"Avvia con Windows",
        L"Esci",
        L"Trascina per spostare \u00B7 Rotella per scalare \u00B7 Tasto destro per bloccare",
    },
    {
        LANG_PORTUGUESE,
        L"Mostrar overlay",
        L"Desbloquear posição (Mover / Escala)",
        L"Perfis",
        L"Camadas",
        L"Opacidade",
        L"Troca automática pelo app ativo",
        L"Ocultar em outros aplicativos",
        L"Destacar teclas pressionadas",
        L"Mostrar números das teclas",
        L"Mostrar Hypershift nas teclas",
        L"Recarregar configurações",
        L"Abrir pasta de perfis",
        L"Redefinir posição e escala",
        L"Iniciar com o Windows",
        L"Sair",
        L"Arraste para mover \u00B7 Roda para escalar \u00B7 Botão direito para travar",
    },
    {
        LANG_POLISH,
        L"Pokaż nakładkę",
        L"Odblokuj pozycję (Przesuń / Skala)",
        L"Profile",
        L"Warstwy",
        L"Przezroczystość",
        L"Automatyczna zmiana wg aktywnego okna",
        L"Ukrywaj w innych aplikacjach",
        L"Podświetlaj wciśnięte klawisze",
        L"Pokaż numery klawiszy",
        L"Pokaż Hypershift na klawiszach",
        L"Przeładuj konfiguracje",
        L"Otwórz folder profili",
        L"Resetuj pozycję i skalę",
        L"Uruchamiaj z systemem Windows",
        L"Zakończ",
        L"Przeciągnij, aby przesunąć \u00B7 Kółko — skala \u00B7 PPM — zablokuj",
    },
    {
        LANG_TURKISH,
        L"Katmanı Göster",
        L"Konumu Aç (Taşı / Ölçek)",
        L"Profiller",
        L"Katmanlar",
        L"Opaklık",
        L"Aktif uygulamaya göre otomatik değiştir",
        L"Eşleşmeyen uygulamalarda gizle",
        L"Basılan tuşları vurgula",
        L"Tuş numaralarını göster",
        L"Tuşlarda Hypershift göster",
        L"Yapılandırmaları yenile",
        L"Profil klasörünü aç",
        L"Konumu ve ölçeği sıfırla",
        L"Windows ile başlat",
        L"Çıkış",
        L"Taşımak için sürükle \u00B7 Ölçek için tekerlek \u00B7 Kilitlemek için sağ tık",
    },
    {
        LANG_JAPANESE,
        L"オーバーレイを表示",
        L"位置のロック解除（移動 / サイズ）",
        L"プロファイル",
        L"レイヤー",
        L"不透明度",
        L"アクティブアプリで自動切替",
        L"対象外アプリでは非表示",
        L"押したキーをハイライト",
        L"キー番号を表示",
        L"キー上に Hypershift を表示",
        L"設定を再読み込み",
        L"プロファイルフォルダを開く",
        L"位置とサイズをリセット",
        L"Windows の起動時に実行",
        L"終了",
        L"ドラッグで移動 \u00B7 ホイールで拡大縮小 \u00B7 右クリックで固定",
    },
    {
        LANG_KOREAN,
        L"오버레이 표시",
        L"위치 잠금 해제 (이동 / 크기)",
        L"프로필",
        L"레이어",
        L"투명도",
        L"활성 앱에 따라 자동 전환",
        L"일치하지 않는 앱에서 숨기기",
        L"누른 키 강조 표시",
        L"키 번호 표시",
        L"키에 Hypershift 표시",
        L"설정 다시 불러오기",
        L"프로필 폴더 열기",
        L"위치 및 크기 초기화",
        L"Windows 시작 시 실행",
        L"종료",
        L"드래그하여 이동 \u00B7 휠로 크기 조절 \u00B7 우클릭으로 잠금",
    },
    {
        LANG_CHINESE_SIMPLIFIED,
        L"显示悬浮层",
        L"解锁位置（拖动 / 缩放）",
        L"配置文件",
        L"按键层",
        L"不透明度",
        L"按活动窗口自动切换",
        L"未匹配应用时隐藏",
        L"实时高亮按下按键",
        L"显示按键编号",
        L"在按键上显示 Hypershift",
        L"重新加载配置",
        L"打开配置文件夹",
        L"重置位置和缩放",
        L"随 Windows 启动",
        L"退出",
        L"拖动移动 \u00B7 滚轮缩放 \u00B7 右键锁定",
    },
};

inline constexpr UiStrings UI_TRADITIONAL_CHINESE = {
    LANG_CHINESE_TRADITIONAL,
    L"顯示懸浮層",
    L"解鎖位置（拖曳 / 縮放）",
    L"設定檔",
    L"按鍵層",
    L"不透明度",
    L"依使用中視窗自動切換",
    L"未符合應用程式時隱藏",
    L"即時高亮按下按鍵",
    L"顯示按鍵編號",
    L"在按鍵上顯示 Hypershift",
    L"重新載入設定",
    L"開啟設定檔資料夾",
    L"重設位置與縮放",
    L"隨 Windows 啟動",
    L"結束",
    L"拖曳移動 \u00B7 滾輪縮放 \u00B7 右鍵鎖定",
};

inline const UiStrings& uiText() {
    const LANGID ui = GetUserDefaultUILanguage();
    const WORD primary = PRIMARYLANGID(ui);
    if (primary == LANG_CHINESE) {
        const WORD sub = SUBLANGID(ui);
        if (sub == SUBLANG_CHINESE_TRADITIONAL || sub == SUBLANG_CHINESE_HONGKONG || sub == SUBLANG_CHINESE_MACAU) {
            return UI_TRADITIONAL_CHINESE;
        }
        return UI_STRINGS[ARRAYSIZE(UI_STRINGS) - 1];
    }
    for (const UiStrings& s : UI_STRINGS) {
        if (s.lang == primary) return s;
    }
    return UI_STRINGS[0];
}

} // namespace gp
