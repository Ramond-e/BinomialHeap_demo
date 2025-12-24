#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QTime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    
    // 设置窗口标题
    setWindowTitle("二项堆演示");
    
    // 创建可视化组件
    visualizer = new HeapVisualizer(this);
    visualizer->setHeap(&heap);
    ui->visualizerLayout->addWidget(visualizer);
    
    // 连接信号和槽
    connect(ui->makeHeapBtn, &QPushButton::clicked, this, &MainWindow::onMakeHeapClicked);
    connect(ui->insertBtn, &QPushButton::clicked, this, &MainWindow::onInsertClicked);
    connect(ui->findMinBtn, &QPushButton::clicked, this, &MainWindow::onFindMinClicked);
    connect(ui->extractMinBtn, &QPushButton::clicked, this, &MainWindow::onExtractMinClicked);
    connect(ui->decreaseKeyBtn, &QPushButton::clicked, this, &MainWindow::onDecreaseKeyClicked);
    connect(ui->deleteNodeBtn, &QPushButton::clicked, this, &MainWindow::onDeleteNodeClicked);
    connect(ui->unionBtn, &QPushButton::clicked, this, &MainWindow::onUnionClicked);
    connect(ui->clearBtn, &QPushButton::clicked, this, &MainWindow::onClearClicked);
    
    // 初始化状态栏
    updateStatusBar();
    logOperation("系统初始化完成");
}

MainWindow::~MainWindow()
{
    delete ui;
}

// 更新状态栏
void MainWindow::updateStatusBar() {
    QString status = QString("堆大小: %1 | ").arg(heap.size());
    
    if (!heap.isEmpty()) {
        try {
            status += QString("最小值: %1").arg(heap.findMin());
        } catch (...) {
            status += "最小值: N/A";
        }
    } else {
        status += "堆为空";
    }
    
    ui->statusbar->showMessage(status);
}

// 记录操作日志
void MainWindow::logOperation(const QString& operation) {
    QString timeStr = QTime::currentTime().toString("hh:mm:ss");
    ui->logText->append(QString("[%1] %2").arg(timeStr, operation));
}

// Make Heap - 创建包含单个元素的堆
// 时间复杂度: O(1)
void MainWindow::onMakeHeapClicked() {
    bool ok;
    int value = QInputDialog::getInt(this, "创建堆", 
                                     "请输入初始值:", 
                                     0, -10000, 10000, 1, &ok);
    if (ok) {
        heap.makeHeap(value);
        visualizer->refresh();
        updateStatusBar();
        logOperation(QString("Make Heap: 创建堆，初始值 = %1 [O(1)]").arg(value));
    }
}

// Insert - 插入新元素
// 时间复杂度: O(log n)
void MainWindow::onInsertClicked() {
    bool ok;
    int value = QInputDialog::getInt(this, "插入元素", 
                                     "请输入要插入的值:", 
                                     0, -10000, 10000, 1, &ok);
    if (ok) {
        heap.insert(value);
        visualizer->refresh();
        updateStatusBar();
        logOperation(QString("Insert: 插入元素 %1 [O(log n)]").arg(value));
    }
}

// Find Min - 查找最小值
// 时间复杂度: O(log n)
void MainWindow::onFindMinClicked() {
    try {
        int minValue = heap.findMin();
        QMessageBox::information(this, "查找最小值", 
                                QString("当前最小值为: %1\n\n时间复杂度: O(log n)").arg(minValue));
        logOperation(QString("Find-Min: 最小值 = %1 [O(log n)]").arg(minValue));
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "错误", e.what());
        logOperation(QString("Find-Min: 失败 - %1").arg(e.what()));
    }
}

// Extract Min - 提取并删除最小值
// 时间复杂度: O(log n)
void MainWindow::onExtractMinClicked() {
    try {
        int minValue = heap.extractMin();
        visualizer->refresh();
        updateStatusBar();
        QMessageBox::information(this, "提取最小值", 
                                QString("提取的最小值为: %1\n\n时间复杂度: O(log n)").arg(minValue));
        logOperation(QString("Extract-Min: 提取最小值 = %1 [O(log n)]").arg(minValue));
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "错误", e.what());
        logOperation(QString("Extract-Min: 失败 - %1").arg(e.what()));
    }
}

// Decrease Key - 减小节点的键值
// 时间复杂度: O(log n)
void MainWindow::onDecreaseKeyClicked() {
    if (heap.isEmpty()) {
        QMessageBox::warning(this, "错误", "堆为空！");
        return;
    }
    
    bool ok;
    int oldKey = QInputDialog::getInt(this, "减小键值", 
                                      "请输入要减小的节点当前键值:", 
                                      0, -10000, 10000, 1, &ok);
    if (!ok) return;
    
    auto node = heap.findNode(oldKey);
    if (!node) {
        QMessageBox::warning(this, "错误", QString("未找到键值为 %1 的节点！").arg(oldKey));
        logOperation(QString("Decrease-Key: 失败 - 未找到键值 %1").arg(oldKey));
        return;
    }
    
    int newKey = QInputDialog::getInt(this, "减小键值", 
                                      QString("当前键值: %1\n请输入新的键值 (必须小于当前值):").arg(oldKey),
                                      oldKey - 1, -10000, oldKey - 1, 1, &ok);
    if (ok) {
        try {
            heap.decreaseKey(node, newKey);
            visualizer->refresh();
            updateStatusBar();
            logOperation(QString("Decrease-Key: %1 -> %2 [O(log n)]").arg(oldKey).arg(newKey));
            QMessageBox::information(this, "成功", 
                                    QString("已将键值从 %1 减小到 %2\n\n时间复杂度: O(log n)").arg(oldKey).arg(newKey));
        } catch (const std::exception& e) {
            QMessageBox::warning(this, "错误", e.what());
            logOperation(QString("Decrease-Key: 失败 - %1").arg(e.what()));
        }
    }
}

// Delete - 删除指定节点
// 时间复杂度: O(log n)
void MainWindow::onDeleteNodeClicked() {
    if (heap.isEmpty()) {
        QMessageBox::warning(this, "错误", "堆为空！");
        return;
    }
    
    bool ok;
    int key = QInputDialog::getInt(this, "删除节点", 
                                   "请输入要删除的节点键值:", 
                                   0, -10000, 10000, 1, &ok);
    if (!ok) return;
    
    auto node = heap.findNode(key);
    if (!node) {
        QMessageBox::warning(this, "错误", QString("未找到键值为 %1 的节点！").arg(key));
        logOperation(QString("Delete: 失败 - 未找到键值 %1").arg(key));
        return;
    }
    
    try {
        heap.deleteNode(node);
        visualizer->refresh();
        updateStatusBar();
        logOperation(QString("Delete: 删除节点 %1 [O(log n)]").arg(key));
        QMessageBox::information(this, "成功", 
                                QString("已删除键值为 %1 的节点\n\n时间复杂度: O(log n)").arg(key));
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "错误", e.what());
        logOperation(QString("Delete: 失败 - %1").arg(e.what()));
    }
}

// Union - 合并两个堆
// 时间复杂度: O(log n)
void MainWindow::onUnionClicked() {
    bool ok;
    QString input = QInputDialog::getText(this, "合并堆", 
                                         "请输入要合并的元素（用空格分隔）:\n例如: 5 10 15 20",
                                         QLineEdit::Normal, "", &ok);
    if (ok && !input.isEmpty()) {
        QStringList values = input.split(' ', Qt::SkipEmptyParts);
        
        auxiliaryHeap.clear();
        for (const QString& val : values) {
            bool convertOk;
            int num = val.toInt(&convertOk);
            if (convertOk) {
                auxiliaryHeap.insert(num);
            }
        }
        
        if (auxiliaryHeap.isEmpty()) {
            QMessageBox::warning(this, "错误", "未输入有效的数值！");
            return;
        }
        
        int auxSize = auxiliaryHeap.size();
        heap.unionHeap(auxiliaryHeap);
        visualizer->refresh();
        updateStatusBar();
        logOperation(QString("Union: 合并了 %1 个元素 [O(log n)]").arg(auxSize));
        QMessageBox::information(this, "成功", 
                                QString("已合并 %1 个元素\n\n时间复杂度: O(log n)").arg(auxSize));
    }
}

// Clear - 清空堆
// 时间复杂度: O(1)
void MainWindow::onClearClicked() {
    if (heap.isEmpty()) {
        QMessageBox::information(this, "提示", "堆已经是空的！");
        return;
    }
    
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "确认", "确定要清空堆吗？",
                                  QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        heap.clear();
        visualizer->refresh();
        updateStatusBar();
        logOperation("Clear: 清空堆 [O(1)]");
    }
}
