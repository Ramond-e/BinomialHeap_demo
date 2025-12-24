#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "BinomialHeap.h"
#include "HeapVisualizer.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // 操作按钮槽函数
    void onMakeHeapClicked();
    void onInsertClicked();
    void onFindMinClicked();
    void onExtractMinClicked();
    void onDecreaseKeyClicked();
    void onDeleteNodeClicked();
    void onUnionClicked();
    void onClearClicked();

private:
    Ui::MainWindow *ui;
    BinomialHeap heap;           // 主堆
    BinomialHeap auxiliaryHeap;  // 辅助堆（用于Union操作）
    HeapVisualizer* visualizer;  // 可视化组件
    
    void updateStatusBar();
    void logOperation(const QString& operation);
};
#endif // MAINWINDOW_H
