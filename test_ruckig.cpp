#include <QApplication>
#include <QWidget>
#include <QTimer>
#include <QCursor>
#include <QPainter>
#include <QDesktopWidget>
#include <QDateTime>

// 引入 Ruckig 库
#include <ruckig/ruckig.hpp>

// 引入 vrep 库
#include"extApi.h"

struct CometParticle {
    QPointF pos;
    qint64 birthTime;
};

class RuckigCometTracker : public QWidget {
public:
    RuckigCometTracker(QWidget *parent = nullptr) : QWidget(parent), otg(0.01) { // 0.01s 是控制周期
        setWindowTitle("Ruckig Smoothed Comet");
        resize(1080, 720);

        // 1. Ruckig 初始化 (2个自由度: X, Y)
        input.max_velocity = {1000.0, 1000.0};      // 限制最大速度
        input.max_acceleration = {3536.0, 3536.0}; // 限制加速度
        input.max_jerk = {353600.0, 353600.0};        // 限制加加速度（让轨迹极度平滑）

        // 初始化当前状态
        input.current_position = {0.0, 0.0};
        input.target_position = {0.0, 0.0};

        QTimer *timer = new QTimer(this);
        connect(timer, &QTimer::timeout, this, &RuckigCometTracker::onTick);
        timer->start(10); // 10ms 采样周期
        
        setStyleSheet("background-color: #050510;");
    }

protected:
    void onTick() {
        // A. 获取并映射原始鼠标位置（作为 Ruckig 的目标）
        QPoint globalPos = QCursor::pos();
        QRect screenRect = QApplication::desktop()->screenGeometry();
        qreal targetX = ((qreal)globalPos.x() / screenRect.width()) * width();
        qreal targetY = ((qreal)globalPos.y() / screenRect.height()) * height();

        if(targetX>1080.0)
        {
            targetX = 1080.0;
        }
        if(targetY>720.0)
        {
            targetY = 720.0;
        }
        // B. 更新 Ruckig 目标
        input.target_position = {targetX, targetY};

        // C. 执行 Ruckig 计算，获取平滑后的下一帧位置
        auto res = otg.update(input, output);
        if (res != ruckig::Finished) {
            // 更新输入状态，为下一帧做准备
            input.current_position = output.new_position;
            input.current_velocity = output.new_velocity;
            input.current_acceleration = output.new_acceleration;
        }

        // D. 使用 Ruckig 输出的平滑坐标更新轨迹
        QPointF smoothedPos(output.new_position[0], output.new_position[1]);
        m_history.append({smoothedPos, QDateTime::currentMSecsSinceEpoch()});

        // 清理 2 秒后的粒子
        while (!m_history.isEmpty() && (QDateTime::currentMSecsSinceEpoch() - m_history.first().birthTime > 2000)) {
            m_history.removeFirst();
        }

        update();
    }

    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        qint64 now = QDateTime::currentMSecsSinceEpoch();
        for (const auto &p : m_history) {
            qreal ratio = qMax(0.0, (2000.0 - (now - p.birthTime)) / 2000.0);
            QColor color = QColor::fromHsvF(0.6, 0.8, 1.0, ratio); // 使用 HSV 颜色空间实现亮蓝色
            
            painter.setBrush(color);
            painter.setPen(Qt::NoPen);
            painter.drawEllipse(p.pos, 8.0 * ratio, 8.0 * ratio);
        }

        // 左上角显示平滑后的坐标
        painter.setPen(Qt::white);
        painter.drawText(20, 30, QString("Smoothed X: %1").arg(output.new_position[0], 0, 'f', 2));
        painter.drawText(20, 50, QString("Smoothed Y: %1").arg(output.new_position[1], 0, 'f', 2));
    }

private:
    // Ruckig 实例
    ruckig::Ruckig<2> otg; 
    ruckig::InputParameter<2> input;
    ruckig::OutputParameter<2> output;

    QList<CometParticle> m_history;
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    RuckigCometTracker window;
    window.show();
    return app.exec();
}