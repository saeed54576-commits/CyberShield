#include "mainwindow.h"
#include "gui/NetworkMapWidget.h"
#include "gui/Theme.h"

#include <QStackedWidget>
#include <QTableWidget>
#include <QHeaderView>
#include <QTextEdit>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QComboBox>
#include <QStyle>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>

// ---------- دوال مساعدة ----------
static QColor severityColor(Severity s)
{
    switch (s) {
    case Severity::LOW:      return QColor(43, 212, 160);
    case Severity::MEDIUM:   return QColor(255, 193, 7);
    case Severity::HIGH:     return QColor(255, 112, 67);
    case Severity::CRITICAL: return QColor(229, 57, 53);
    }
    return Qt::white;
}

static QTableWidgetItem* makeItem(const QString &text)
{
    auto *it = new QTableWidgetItem(text);
    it->setFlags(it->flags() & ~Qt::ItemIsEditable);
    return it;
}

static QTableWidgetItem* makeSeverityItem(Severity s)
{
    auto *it = makeItem(QString::fromStdString(toString(s)));
    it->setForeground(severityColor(s));
    QFont f = it->font();
    f.setBold(true);
    it->setFont(f);
    return it;
}

static QFrame* makeCard(const QString &title, const QString &accent, QLabel *&valueLabel)
{
    auto *card = new QFrame;
    card->setObjectName("card");
    card->setProperty("accent", accent);
    auto *lay = new QVBoxLayout(card);
    lay->setContentsMargins(16, 14, 16, 14);
    valueLabel = new QLabel("0");
    valueLabel->setObjectName("cardValue");
    auto *t = new QLabel(title);
    t->setObjectName("cardTitle");
    lay->addWidget(valueLabel);
    lay->addWidget(t);
    return card;
}

static void setupTable(QTableWidget *t, const QStringList &headers)
{
    t->setColumnCount(headers.size());
    t->setHorizontalHeaderLabels(headers);
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->setAlternatingRowColors(true);
    t->setShowGrid(false);
    t->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    t->verticalHeader()->setVisible(false);
    t->verticalHeader()->setDefaultSectionSize(38);
}

// ---------- الواجهة ----------
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("CyberShield - Network Threat Simulation & Analysis");
    resize(1250, 780);
    setStyleSheet(Theme::styleSheet());

    auto *central = new QWidget;
    central->setObjectName("central");
    auto *root = new QHBoxLayout(central);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    root->addWidget(buildSidebar());

    // الجزء اليمين: Top bar + الصفحات
    auto *right = new QWidget;
    auto *rlay = new QVBoxLayout(right);
    rlay->setContentsMargins(0, 0, 0, 0);
    rlay->setSpacing(0);

    auto *top = new QWidget;
    top->setObjectName("topbar");
    top->setFixedHeight(48);
    auto *tlay = new QHBoxLayout(top);
    tlay->setContentsMargins(20, 0, 20, 0);
    pageTitle = new QLabel("Dashboard");
    pageTitle->setObjectName("pageTitle");
    tlay->addWidget(pageTitle);
    tlay->addStretch();
    auto *sim = new QLabel("●  SIMULATION MODE");
    sim->setStyleSheet("color:#2bd4a0; font-size:11px; font-weight:bold;");
    tlay->addWidget(sim);
    rlay->addWidget(top);

    pages = new QStackedWidget;
    pages->addWidget(buildDashboard());
    pages->addWidget(buildMapPage());
    pages->addWidget(buildSimulatorPage());
    pages->addWidget(buildAlertsPage());
    pages->addWidget(buildHistoryPage());
    pages->addWidget(buildReportPage());

    auto *pageHolder = new QWidget;
    auto *play = new QVBoxLayout(pageHolder);
    play->setContentsMargins(20, 20, 20, 20);
    play->addWidget(pages);
    rlay->addWidget(pageHolder, 1);

    root->addWidget(right, 1);
    setCentralWidget(central);

    switchPage(0);
    refreshAll();
}

QWidget* MainWindow::buildSidebar()
{
    auto *side = new QWidget;
    side->setObjectName("sidebar");
    side->setFixedWidth(210);
    auto *lay = new QVBoxLayout(side);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);

    auto *logo = new QLabel("CyberShield");
    logo->setObjectName("logo");
    auto *sub = new QLabel("THREAT SIMULATION & ANALYSIS");
    sub->setObjectName("logoSub");
    lay->addWidget(logo);
    lay->addWidget(sub);

    const QStringList names = {"Dashboard", "Network Map", "Attack Simulator",
                               "Live Alerts", "Attack History", "Reports"};
    for (int i = 0; i < names.size(); ++i) {
        auto *b = new QPushButton(names[i]);
        b->setObjectName("nav");
        b->setCursor(Qt::PointingHandCursor);
        b->setProperty("active", false);
        connect(b, &QPushButton::clicked, this, [this, i]() { switchPage(i); });
        navButtons.push_back(b);
        lay->addWidget(b);
    }
    lay->addStretch();

    auto *user = new QLabel("admin@cybershield.com");
    user->setObjectName("user");
    lay->addWidget(user);
    return side;
}

void MainWindow::switchPage(int index)
{
    pages->setCurrentIndex(index);
    for (int i = 0; i < static_cast<int>(navButtons.size()); ++i) {
        navButtons[i]->setProperty("active", i == index);
        navButtons[i]->style()->unpolish(navButtons[i]);
        navButtons[i]->style()->polish(navButtons[i]);
    }
    pageTitle->setText(navButtons[index]->text());
}

QWidget* MainWindow::buildDashboard()
{
    auto *page = new QWidget;
    auto *lay = new QVBoxLayout(page);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(16);

    auto *row = new QHBoxLayout;
    row->setSpacing(14);
    row->addWidget(makeCard("Attacks Simulated", "orange", lblAttacks));
    row->addWidget(makeCard("Total Alerts", "orange", lblAlerts));
    row->addWidget(makeCard("Critical Alerts", "red", lblCritical));
    row->addWidget(makeCard("Affected Devices", "green", lblAffected));
    lay->addLayout(row);

    auto *box = new QFrame;
    box->setObjectName("card");
    auto *blay = new QVBoxLayout(box);
    blay->setContentsMargins(16, 14, 16, 14);
    auto *t = new QLabel("RECENT ALERTS");
    t->setObjectName("sectionTitle");
    blay->addWidget(t);

    lblStatus = new QLabel;
    lblStatus->setObjectName("muted");
    blay->addWidget(lblStatus);

    recentTable = new QTableWidget;
    setupTable(recentTable, {"ATTACK", "SOURCE", "TARGET", "SEVERITY", "TIME"});
    blay->addWidget(recentTable);
    lay->addWidget(box, 1);
    return page;
}

QWidget* MainWindow::buildMapPage()
{
    auto *frame = new QFrame;
    frame->setObjectName("card");
    auto *lay = new QVBoxLayout(frame);
    lay->setContentsMargins(4, 4, 4, 4);
    mapWidget = new NetworkMapWidget(&ctrl);
    lay->addWidget(mapWidget);
    return frame;
}

QWidget* MainWindow::buildSimulatorPage()
{
    auto *page = new QWidget;
    auto *lay = new QVBoxLayout(page);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(16);

    auto *info = new QLabel("Configure the attack, then press Start. Everything is virtual - no real network is touched.");
    info->setObjectName("muted");
    lay->addWidget(info);

    auto *card = new QFrame;
    card->setObjectName("card");
    card->setProperty("accent", "orange");
    auto *form = new QGridLayout(card);
    form->setContentsMargins(20, 18, 20, 18);
    form->setHorizontalSpacing(16);
    form->setVerticalSpacing(12);

    auto addRow = [&](int row, const QString &label, QComboBox *box) {
        auto *l = new QLabel(label);
        l->setObjectName("cardTitle");
        form->addWidget(l, row, 0);
        form->addWidget(box, row, 1);
    };

    cmbType = new QComboBox;
    cmbType->addItem("DDoS (Botnet)",      static_cast<int>(AttackType::DDOS));
    cmbType->addItem("Port Scanning",      static_cast<int>(AttackType::PORT_SCAN));
    cmbType->addItem("Brute Force",        static_cast<int>(AttackType::BRUTE_FORCE));
    cmbType->addItem("Suspicious Traffic", static_cast<int>(AttackType::SUSPICIOUS_TRAFFIC));
    addRow(0, "ATTACK TYPE", cmbType);

    cmbAttacker = new QComboBox;
    for (const auto &ip : ctrl.network().pcIps())
        cmbAttacker->addItem(QString::fromStdString(ip), QString::fromStdString(ip));
    addRow(1, "ATTACKER (PC)", cmbAttacker);

    cmbTarget = new QComboBox;
    for (const auto &d : ctrl.network().graph().allDevices())
        cmbTarget->addItem(QString("%1   (%2)")
                               .arg(QString::fromStdString(d.ip),
                                    QString::fromStdString(toString(d.type))),
                           QString::fromStdString(d.ip));
    cmbTarget->setCurrentIndex(1);   // أول سيرفر
    addRow(2, "TARGET", cmbTarget);

    cmbIntensity = new QComboBox;
    cmbIntensity->addItem("Low",    static_cast<int>(Intensity::LOW));
    cmbIntensity->addItem("Medium", static_cast<int>(Intensity::MEDIUM));
    cmbIntensity->addItem("High",   static_cast<int>(Intensity::HIGH));
    cmbIntensity->setCurrentIndex(1);
    addRow(3, "INTENSITY", cmbIntensity);

    auto *start = new QPushButton("▷  Start Attack");
    start->setObjectName("primary");
    start->setCursor(Qt::PointingHandCursor);
    form->addWidget(start, 4, 0, 1, 2);
    connect(start, &QPushButton::clicked, this, [this]() { runAttack(); });

    form->setColumnStretch(1, 1);
    lay->addWidget(card);

    auto *row = new QHBoxLayout;
    auto *undo = new QPushButton("Undo Last Attack");
    undo->setObjectName("secondary");
    auto *reset = new QPushButton("Reset All");
    reset->setObjectName("secondary");
    row->addWidget(undo);
    row->addWidget(reset);
    row->addStretch();
    lay->addLayout(row);
    connect(undo,  &QPushButton::clicked, this, [this]() { undoLast(); });
    connect(reset, &QPushButton::clicked, this, [this]() { resetAll(); });

    lblResult = new QLabel("Last run result will appear here.");
    lblResult->setObjectName("resultBox");
    lblResult->setWordWrap(true);
    lay->addWidget(lblResult);
    lay->addStretch();
    return page;
}

QWidget* MainWindow::buildAlertsPage()
{
    alertsTable = new QTableWidget;
    setupTable(alertsTable, {"ID", "ATTACK TYPE", "SOURCE IP", "TARGET IP", "SEVERITY", "DETECTION TIME"});
    return alertsTable;
}

QWidget* MainWindow::buildHistoryPage()
{
    historyTable = new QTableWidget;
    setupTable(historyTable, {"#", "ATTACK", "EVENTS", "ALERTS", "MAX SEVERITY", "SOURCE", "TARGET"});
    return historyTable;
}

QWidget* MainWindow::buildReportPage()
{
    reportView = new QTextEdit;
    reportView->setReadOnly(true);
    reportView->setFontFamily("Consolas");
    reportView->setFontPointSize(11);
    return reportView;
}

// ---------- العمليات ----------
void MainWindow::runAttack()
{
    AttackConfig cfg;
    cfg.type = static_cast<AttackType>(cmbType->currentData().toInt());
    cfg.attackerIp = cmbAttacker->currentData().toString().toStdString();
    cfg.targetIp = cmbTarget->currentData().toString().toStdString();
    cfg.intensity = static_cast<Intensity>(cmbIntensity->currentData().toInt());

    if (cfg.attackerIp == cfg.targetIp) {
        lblResult->setText("Attacker and target must be different devices.");
        return;
    }

    ctrl.runAttack(cfg);

    const AttackRecord &r = ctrl.attackHistory().back();
    lblResult->setText(
        QString("Detection: caught %1 (%2 intensity) | %3 events, %4 alert(s) | Max severity: %5\n"
                "Source: %6   →   Target: %7\n%8")
            .arg(QString::fromStdString(toString(r.type)))
            .arg(QString::fromStdString(r.intensity))
            .arg(r.eventCount)
            .arg(r.alertCount)
            .arg(QString::fromStdString(toString(r.maxSeverity)))
            .arg(QString::fromStdString(r.attacker))
            .arg(QString::fromStdString(r.target))
            .arg(QString::fromStdString(r.note)));

    refreshAll();
}

void MainWindow::undoLast()
{
    lblResult->setText(ctrl.undoLast() ? "Last attack undone. Devices reset to Normal."
                                       : "Nothing to undo.");
    refreshAll();
}

void MainWindow::resetAll()
{
    ctrl.resetAll();
    lblResult->setText("Everything was reset.");
    refreshAll();
}

void MainWindow::refreshAll()
{
    const auto &alerts = ctrl.alerts();
    const auto &history = ctrl.attackHistory();

    // ----- Dashboard -----
    int critical = 0;
    for (const auto &a : alerts)
        if (a.severity == Severity::CRITICAL) critical++;

    int affected = 0;
    for (const auto &d : ctrl.network().graph().allDevices())
        if (d.status != DeviceStatus::NORMAL) affected++;

    lblAttacks->setText(QString::number(history.size()));
    lblAlerts->setText(QString::number(alerts.size()));
    lblCritical->setText(QString::number(critical));
    lblAffected->setText(QString::number(affected));

    if (!history.empty()) {
        const AttackRecord &r = history.back();
        lblStatus->setText(QString("Last attack: %1  |  Max severity: %2  |  Target: %3")
                               .arg(QString::fromStdString(toString(r.type)))
                               .arg(QString::fromStdString(toString(r.maxSeverity)))
                               .arg(QString::fromStdString(r.target)));
    } else {
        lblStatus->setText("No attack simulated yet. Open the Attack Simulator.");
    }

    // ----- Recent alerts (آخر 6) -----
    recentTable->setRowCount(0);
    int shown = 0;
    for (int i = static_cast<int>(alerts.size()) - 1; i >= 0 && shown < 6; --i, ++shown) {
        const Alert &a = alerts[i];
        int row = recentTable->rowCount();
        recentTable->insertRow(row);
        recentTable->setItem(row, 0, makeItem(QString::fromStdString(toString(a.attackType))));
        recentTable->setItem(row, 1, makeItem(QString::fromStdString(a.sourceIp)));
        recentTable->setItem(row, 2, makeItem(QString::fromStdString(a.targetIp)));
        recentTable->setItem(row, 3, makeSeverityItem(a.severity));
        recentTable->setItem(row, 4, makeItem(QString("t = %1 s").arg(a.detectionTime)));
    }

    // ----- Live Alerts (الأحدث فوق) -----
    alertsTable->setRowCount(0);
    for (int i = static_cast<int>(alerts.size()) - 1; i >= 0; --i) {
        const Alert &a = alerts[i];
        int row = alertsTable->rowCount();
        alertsTable->insertRow(row);
        alertsTable->setItem(row, 0, makeItem(QString::number(a.id)));
        alertsTable->setItem(row, 1, makeItem(QString::fromStdString(toString(a.attackType))));
        alertsTable->setItem(row, 2, makeItem(QString::fromStdString(a.sourceIp)));
        alertsTable->setItem(row, 3, makeItem(QString::fromStdString(a.targetIp)));
        alertsTable->setItem(row, 4, makeSeverityItem(a.severity));
        alertsTable->setItem(row, 5, makeItem(QString("t = %1 s").arg(a.detectionTime)));
    }

    // ----- Attack History -----
    historyTable->setRowCount(0);
    for (const auto &r : history) {
        int row = historyTable->rowCount();
        historyTable->insertRow(row);
        historyTable->setItem(row, 0, makeItem(QString::number(r.id)));
        historyTable->setItem(row, 1, makeItem(QString::fromStdString(toString(r.type))));
        historyTable->setItem(row, 2, makeItem(QString::number(r.eventCount)));
        historyTable->setItem(row, 3, makeItem(QString::number(r.alertCount)));
        historyTable->setItem(row, 4, makeSeverityItem(r.maxSeverity));
        historyTable->setItem(row, 5, makeItem(QString::fromStdString(r.attacker)));
        historyTable->setItem(row, 6, makeItem(QString::fromStdString(r.target)));
    }

    // ----- Report + Map -----
    reportView->setPlainText(QString::fromStdString(ctrl.generateReport()));
    mapWidget->update();
}