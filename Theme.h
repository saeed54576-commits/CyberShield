#ifndef THEME_H
#define THEME_H

#include <QString>

namespace Theme {

inline QString styleSheet()
{
    return R"(
    QMainWindow, QWidget#central { background: #0b0b0d; }
    QWidget { color: #e6e6e6; font-family: "Segoe UI"; font-size: 13px; }

    /* ---------- Sidebar ---------- */
    QWidget#sidebar { background: #0f0f11; border-right: 1px solid #1c1c20; }
    QLabel#logo { color: #ff5722; font-size: 26px; font-weight: bold; padding: 18px 16px 2px 16px; }
    QLabel#logoSub { color: #6b6b73; font-size: 9px; padding: 0 16px 16px 16px; }
    QPushButton#nav {
        background: transparent; color: #a0a0a8; border: none;
        text-align: left; padding: 11px 16px; font-size: 13px;
    }
    QPushButton#nav:hover { background: #17171a; color: #ffffff; }
    QPushButton#nav[active="true"] {
        background: #2a1209; color: #ff5722; font-weight: bold;
        border-left: 3px solid #ff5722;
    }
    QLabel#user { color: #8a8a92; padding: 12px 16px; border-top: 1px solid #1c1c20; }

    /* ---------- Top bar ---------- */
    QWidget#topbar { background: #0f0f11; border-bottom: 1px solid #1c1c20; }
    QLabel#pageTitle { font-size: 14px; font-weight: bold; color: #ffffff; }

    /* ---------- Cards ---------- */
    QFrame#card {
        background: #121214; border: 1px solid #1f1f23; border-radius: 8px;
    }
    QFrame#card[accent="orange"] { border-left: 3px solid #ff5722; }
    QFrame#card[accent="green"]  { border-left: 3px solid #2bd4a0; }
    QFrame#card[accent="red"]    { border-left: 3px solid #e53935; }
    QLabel#cardValue { font-size: 30px; font-weight: bold; color: #ffffff; }
    QLabel#cardTitle { color: #7a7a82; font-size: 11px; }
    QLabel#sectionTitle { font-size: 12px; font-weight: bold; color: #ffffff; letter-spacing: 1px; }
    QLabel#muted { color: #8a8a92; }
    QLabel#resultBox {
        background: #0f0f11; border: 1px solid #1f1f23; border-radius: 6px;
        padding: 12px; color: #2bd4a0;
    }

    /* ---------- Buttons ---------- */
    QPushButton#primary {
        background: #ff5722; color: white; border: none; border-radius: 4px;
        padding: 10px 14px; font-weight: bold;
    }
    QPushButton#primary:hover { background: #ff7043; }
    QPushButton#secondary {
        background: #121214; color: #e6e6e6; border: 1px solid #26262b;
        border-radius: 4px; padding: 10px 14px;
    }
    QPushButton#secondary:hover { background: #1a1a1e; }

    QComboBox {
        background: #0f0f11; border: 1px solid #26262b; border-radius: 4px;
        padding: 8px 10px; min-width: 280px;
    }
    QComboBox QAbstractItemView {
        background: #121214; color: #e6e6e6; selection-background-color: #2a1209;
    }

    /* ---------- Tables ---------- */
    QTableWidget {
        background: #121214; alternate-background-color: #151518;
        border: 1px solid #1f1f23; border-radius: 8px;
        gridline-color: #1c1c20; selection-background-color: #2a1209;
    }
    QHeaderView::section {
        background: #121214; color: #7a7a82; border: none;
        border-bottom: 1px solid #1f1f23; padding: 8px; font-size: 11px;
    }
    QTextEdit {
        background: #0f0f11; border: 1px solid #1f1f23; border-radius: 8px;
        padding: 10px; color: #cfcfd4;
    }
    QScrollBar:vertical { background: #0b0b0d; width: 10px; }
    QScrollBar::handle:vertical { background: #2a2a30; border-radius: 5px; }
    )";
}

} // namespace Theme

#endif // THEME_H