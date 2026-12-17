#ifndef MEMORYMODEL_H
#define MEMORYMODEL_H

#include <QAbstractTableModel>

class EmulatorController;

class MemoryModel: public QAbstractTableModel
{
    Q_OBJECT
public:
    MemoryModel(
        const EmulatorController* controller,
        QObject* parent = nullptr
        );
    int rowCount(
        const QModelIndex& parent = QModelIndex()
        ) const override;

    int columnCount(
        const QModelIndex& parent = QModelIndex()
        ) const override;

    QVariant data(
        const QModelIndex& index,
        int role = Qt::DisplayRole
        ) const override;

    QVariant headerData(
        int section,
        Qt::Orientation orientation,
        int role = Qt::DisplayRole
        ) const override;
public slots:
    void refresh();

private:
    const EmulatorController* m_controller;
};

#endif // MEMORYMODEL_H
