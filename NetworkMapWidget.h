#ifndef NETWORKMAPWIDGET_H
#define NETWORKMAPWIDGET_H

#include <QWidget>
#include <QPainter>
#include <QColor>
#include <vector>
#include <algorithm>
#include <cmath>
#include "app/CyberShieldController.h"

class NetworkMapWidget : public QWidget {
public:
    explicit NetworkMapWidget(CyberShieldController *c, QWidget *parent = nullptr)
        : QWidget(parent), ctrl(c) { setMinimumSize(500, 400); }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.fillRect(rect(), QColor(20, 24, 33));

        const Graph &g = ctrl->network().graph();
        int n = g.deviceCount();
        if (n == 0) return;

        QPointF center(width() / 2.0, height() / 2.0);
        double r = std::min(width(), height()) * 0.36;

        // عدد الـ PCs
        int pcCount = 0;
        for (const auto &d : g.allDevices())
            if (d.type == DeviceType::PC) pcCount++;

        // حساب مواقع الأجهزة
        std::vector<QPointF> pos(n);
        int pcIdx = 0, srvIdx = 0;
        const double PI = 3.14159265358979;
        for (int i = 0; i < n; ++i) {
            const Device &d = g.getDevice(i);
            if (d.type == DeviceType::ROUTER) {
                pos[i] = center;
            } else if (d.type == DeviceType::SERVER) {
                double dx = (srvIdx == 0 ? -0.35 : 0.35) * r;
                pos[i] = QPointF(center.x() + dx, center.y());
                srvIdx++;
            } else {
                double ang = 2 * PI * pcIdx / std::max(1, pcCount) + PI / 10;
                pos[i] = QPointF(center.x() + r * std::cos(ang),
                                 center.y() + r * std::sin(ang));
                pcIdx++;
            }
        }

        // الاتصالات (Edges)
        p.setPen(QPen(QColor(90, 100, 120), 2));
        for (int a = 0; a < n; ++a)
            for (int b : g.neighbors(a))
                if (b > a) p.drawLine(pos[a], pos[b]);

        // خطوط الهجوم (مهاجم -> هدف)
        p.setPen(QPen(QColor(229, 57, 53), 3, Qt::DashLine));
        for (const auto &ln : ctrl->attackLines()) {
            int a = g.findByIp(ln.first);
            int b = g.findByIp(ln.second);
            if (a >= 0 && b >= 0) p.drawLine(pos[a], pos[b]);
        }


        // الأجهزة (Nodes)
        QFont small = font();
        small.setPointSize(8);
        p.setFont(small);
        for (int i = 0; i < n; ++i) {
            const Device &d = g.getDevice(i);
            double rad = (d.type == DeviceType::PC) ? 18 : 24;
            p.setPen(QPen(Qt::white, 2));
            p.setBrush(colorFor(d.status));
            p.drawEllipse(pos[i], rad, rad);

            QString letter = (d.type == DeviceType::ROUTER) ? "R"
                             : (d.type == DeviceType::SERVER) ? "S" : "PC";
            p.setPen(Qt::black);
            p.drawText(QRectF(pos[i].x() - rad, pos[i].y() - rad, rad * 2, rad * 2),
                       Qt::AlignCenter, letter);

            p.setPen(Qt::white);
            p.drawText(QRectF(pos[i].x() - 60, pos[i].y() + rad + 2, 120, 16),
                       Qt::AlignCenter, QString::fromStdString(d.ip));
        }

        // Legend
        drawLegend(p, 12, 12, QColor(67, 160, 71), "Normal");
        drawLegend(p, 12, 32, QColor(229, 57, 53), "Under Attack");
        drawLegend(p, 12, 52, QColor(255, 152, 0), "Compromised");
        drawLegend(p, 12, 72, QColor(130, 130, 130), "Offline");
    }

private:
    CyberShieldController *ctrl;

    static QColor colorFor(DeviceStatus s) {
        switch (s) {
        case DeviceStatus::NORMAL:       return QColor(67, 160, 71);
        case DeviceStatus::UNDER_ATTACK: return QColor(229, 57, 53);
        case DeviceStatus::COMPROMISED:  return QColor(255, 152, 0);
        case DeviceStatus::OFFLINE:      return QColor(130, 130, 130);
        }
        return Qt::gray;
    }

    void drawLegend(QPainter &p, int x, int y, const QColor &c, const QString &text) {
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawEllipse(x, y, 12, 12);
        p.setPen(Qt::white);
        p.drawText(x + 18, y + 11, text);
    }
};

#endif // NETWORKMAPWIDGET_H