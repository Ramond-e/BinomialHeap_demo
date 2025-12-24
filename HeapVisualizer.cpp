#include "HeapVisualizer.h"
#include <QPaintEvent>
#include <algorithm>
#include <cmath>

HeapVisualizer::HeapVisualizer(QWidget* parent) 
    : QWidget(parent), heap(nullptr) {
    setMinimumSize(800, 600);
    setStyleSheet("background-color: white;");
}

void HeapVisualizer::setHeap(BinomialHeap* h) {
    heap = h;
    refresh();
}

void HeapVisualizer::refresh() {
    calculatePositions();
    update();
}

// 计算所有节点的位置
void HeapVisualizer::calculatePositions() {
    nodePositions.clear();
    
    if (!heap || heap->isEmpty()) {
        return;
    }
    
    int currentX = START_X;
    auto root = heap->getHead();
    
    // 遍历每棵二项树
    while (root) {
        int treeWidth = calculateTreePositions(root, currentX, START_Y, 0);
        currentX += treeWidth + TREE_SPACING;
        root = root->sibling;
    }
}

// 递归计算单棵树的节点位置，返回树的宽度
int HeapVisualizer::calculateTreePositions(std::shared_ptr<BinomialNode> node, 
                                           int x, int y, int level) {
    if (!node) return 0;
    
    // 存储节点位置
    nodePositions[node.get()] = QPoint(x, y);
    
    // 处理子节点
    int currentX = x;
    auto child = node->child;
    int maxWidth = 0;
    
    while (child) {
        int childWidth = calculateTreePositions(child, currentX, 
                                                y + VERTICAL_SPACING, level + 1);
        currentX += childWidth + HORIZONTAL_SPACING;
        maxWidth += childWidth + HORIZONTAL_SPACING;
        child = child->sibling;
    }
    
    if (maxWidth > 0) {
        maxWidth -= HORIZONTAL_SPACING; // 移除最后一个间距
    } else {
        maxWidth = NODE_RADIUS * 2;
    }
    
    // 如果有子节点，将父节点居中
    if (node->child) {
        int firstChildX = nodePositions[node->child.get()].x();
        BinomialNode* lastChild = node->child.get();
        auto temp = node->child;
        while (temp->sibling) {
            temp = temp->sibling;
            lastChild = temp.get();
        }
        int lastChildX = nodePositions[lastChild].x();
        int centerX = (firstChildX + lastChildX) / 2;
        nodePositions[node.get()] = QPoint(centerX, y);
    }
    
    return std::max(maxWidth, NODE_RADIUS * 2);
}

// 获取子树宽度
int HeapVisualizer::getSubtreeWidth(std::shared_ptr<BinomialNode> node) {
    if (!node) return 0;
    
    if (!node->child) {
        return NODE_RADIUS * 2;
    }
    
    int width = 0;
    auto child = node->child;
    while (child) {
        width += getSubtreeWidth(child) + HORIZONTAL_SPACING;
        child = child->sibling;
    }
    
    return std::max(width - HORIZONTAL_SPACING, NODE_RADIUS * 2);
}

// 绘制节点
void HeapVisualizer::drawNode(QPainter& painter, std::shared_ptr<BinomialNode> node) {
    if (!node) return;
    
    auto it = nodePositions.find(node.get());
    if (it == nodePositions.end()) return;
    
    QPoint pos = it->second;
    
    // 绘制圆形节点
    painter.setBrush(QColor(135, 206, 250)); // 浅蓝色
    painter.setPen(QPen(Qt::black, 2));
    painter.drawEllipse(pos, NODE_RADIUS, NODE_RADIUS);
    
    // 绘制键值
    painter.setPen(Qt::black);
    QFont font = painter.font();
    font.setPointSize(10);
    font.setBold(true);
    painter.setFont(font);
    
    QString text = QString::number(node->key);
    QRect textRect(pos.x() - NODE_RADIUS, pos.y() - NODE_RADIUS, 
                   NODE_RADIUS * 2, NODE_RADIUS * 2);
    painter.drawText(textRect, Qt::AlignCenter, text);
    
    // 绘制度数标签
    font.setPointSize(8);
    font.setBold(false);
    painter.setFont(font);
    painter.setPen(QColor(96, 96, 96)); // 深灰色，低调不显眼
    QString degreeText = QString("B%1").arg(node->degree);
    painter.drawText(pos.x() - 15, pos.y() - NODE_RADIUS - 5, degreeText);
}

// 绘制连接线
void HeapVisualizer::drawEdge(QPainter& painter, const QPoint& from, const QPoint& to) {
    painter.setPen(QPen(QColor(120, 120, 120), 2)); // 中灰色，容易看清且不抢眼
    
    // 计算线的起点和终点（圆的边缘）
    double angle = std::atan2(to.y() - from.y(), to.x() - from.x());
    QPoint start(from.x() + NODE_RADIUS * std::cos(angle),
                 from.y() + NODE_RADIUS * std::sin(angle));
    QPoint end(to.x() - NODE_RADIUS * std::cos(angle),
               to.y() - NODE_RADIUS * std::sin(angle));
    
    painter.drawLine(start, end);
}

// 递归绘制树
void HeapVisualizer::drawTree(QPainter& painter, std::shared_ptr<BinomialNode> node) {
    if (!node) return;
    
    auto parentIt = nodePositions.find(node.get());
    if (parentIt == nodePositions.end()) return;
    
    // 绘制到子节点的连线
    auto child = node->child;
    while (child) {
        auto childIt = nodePositions.find(child.get());
        if (childIt != nodePositions.end()) {
            drawEdge(painter, parentIt->second, childIt->second);
        }
        drawTree(painter, child);
        child = child->sibling;
    }
    
    // 绘制当前节点
    drawNode(painter, node);
}

// 绘制事件
void HeapVisualizer::paintEvent(QPaintEvent* event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    if (!heap || heap->isEmpty()) {
        painter.setPen(Qt::gray);
        QFont font = painter.font();
        font.setPointSize(14);
        painter.setFont(font);
        painter.drawText(rect(), Qt::AlignCenter, "二项堆为空");
        return;
    }
    
    // 绘制每棵二项树
    auto root = heap->getHead();
    while (root) {
        drawTree(painter, root);
        root = root->sibling;
    }
}

