#include <QApplication>
#include <QWidget>
#include <QTimer>
#include <QCursor>
#include <QPainter>
#include <QList>
#include <QDateTime>
#include <QDesktopWidget>
#include <QString>


// 定义彗星粒子结构 ??
struct CometParticle {
    QPointF pos;       // 映射后的窗口坐标
    qint64 birthTime;  // 粒子的“出生时间”
};

class HalleyTracker : public QWidget {
public:
    HalleyTracker(QWidget *parent = nullptr) : QWidget(parent) {
        setWindowTitle("Halley's Comet Tracker");
        resize(1080, 720);
        
        // 设置深邃的星空背景 ?
        QPalette pal = palette();
        pal.setColor(QPalette::Background, QColor(10, 10, 25));
        setAutoFillBackground(true);
        setPalette(pal);

        // 定时器：每 10ms 刷新一次位置和画布
        QTimer *timer = new QTimer(this);
        connect(timer, &QTimer::timeout, this, &HalleyTracker::updateMovement);
        timer->start(10);

    }

protected:
    void updateMovement() {
        qint64 currentTime = QDateTime::currentMSecsSinceEpoch();

        // 1. 获取全局坐标并进行线性映射 ??
        QPoint globalPos = QCursor::pos();
        QRect screenRect = QApplication::desktop()->screenGeometry();
        
        qreal xRatio = (qreal)globalPos.x() / screenRect.width();
        qreal yRatio = (qreal)globalPos.y() / screenRect.height();
        
        // 将全局坐标映射到当前窗口大小
        m_currentLocalPos = QPointF(xRatio * width(), yRatio * height());

        // 2. 将当前点存入历史轨迹
        m_history.append({m_currentLocalPos, currentTime});

        // 3. 移除生存超过 2000ms (2秒) 的粒子 ?
        while (!m_history.isEmpty() && (currentTime - m_history.first().birthTime > 2000)) {
            m_history.removeFirst();
        }
        
        // 4. 请求重绘
        update();
    }

    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing); // 抗锯齿让粒子更圆润

        qint64 currentTime = QDateTime::currentMSecsSinceEpoch();

        // --- 绘制轨迹粒子 ---
        for (const auto &p : m_history) {
            // 计算寿命比例 (1.0 -> 0.0)
            qint64 age = currentTime - p.birthTime;
            qreal ratio = qMax(0.0, (2000.0 - age) / 2000.0);

            // 同步衰减：透明度和半径随比例变小 ?
            QColor cometColor(135, 206, 250); // 天蓝色
            cometColor.setAlphaF(ratio);
            
            qreal radius = 3.0 * ratio; // 初始最大半径为 10

            painter.setBrush(cometColor);
            painter.setPen(Qt::NoPen);
            painter.drawEllipse(p.pos, radius, radius);
        }

        // --- 绘制左上角实时坐标 (带遮罩) ---
        drawCoordinateOverlay(painter);

        
    }

private:
    void drawCoordinateOverlay(QPainter &painter) {
        QString text = QString("Local X: %1\nLocal Y: %2")
                        .arg(m_currentLocalPos.x(), 0, 'f', 1)
                        .arg(m_currentLocalPos.y(), 0, 'f', 1);

        QRect textRect(15, 15, 160, 60);

        // 绘制半透明黑色遮罩 ?
        painter.setBrush(QColor(0, 0, 0, 150));
        painter.setPen(QColor(0, 191, 255)); // 青蓝色边框
        painter.drawRoundedRect(textRect, 5, 5);

        // 绘制文字内容 ??
        painter.setPen(Qt::white);
        painter.setFont(QFont("Consolas", 10, QFont::Bold));
        painter.drawText(textRect.adjusted(10, 5, 0, 0), Qt::AlignLeft | Qt::AlignVCenter, text);
    }

    QList<CometParticle> m_history;
    QPointF m_currentLocalPos;

   
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    HalleyTracker window;
    window.show();
    return app.exec();
}