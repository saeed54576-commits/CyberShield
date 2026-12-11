#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <vector>
#include "app/CyberShieldController.h"

class QComboBox;
class QStackedWidget;
class QTableWidget;
class QTextEdit;
class QLabel;
class QPushButton;
class QFrame;
class NetworkMapWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    CyberShieldController ctrl;

    QStackedWidget *pages = nullptr;
    QLabel *pageTitle = nullptr;
    std::vector<QPushButton*> navButtons;

    NetworkMapWidget *mapWidget = nullptr;
    QTableWidget *alertsTable = nullptr;
    QTableWidget *historyTable = nullptr;
    QTableWidget *recentTable = nullptr;
    QTextEdit *reportView = nullptr;

    QLabel *lblAttacks = nullptr;
    QLabel *lblAlerts = nullptr;
    QLabel *lblCritical = nullptr;
    QLabel *lblAffected = nullptr;
    QLabel *lblStatus = nullptr;
    QLabel *lblResult = nullptr;
    QComboBox *cmbType = nullptr;
    QComboBox *cmbAttacker = nullptr;
    QComboBox *cmbTarget = nullptr;
    QComboBox *cmbIntensity = nullptr;

    QWidget *buildSidebar();
    QWidget *buildDashboard();
    QWidget *buildMapPage();
    QWidget *buildSimulatorPage();
    QWidget *buildAlertsPage();
    QWidget *buildHistoryPage();
    QWidget *buildReportPage();

    void switchPage(int index);
    void runAttack();
    void undoLast();
    void resetAll();
    void refreshAll();
};

#endif // MAINWINDOW_H