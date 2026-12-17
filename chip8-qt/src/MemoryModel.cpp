#include "MemoryModel.h"
#include "EmulatorController.h"
#include "core.h"

#include <QString>

constexpr int BYTES_PER_ROW = 16;

QString toHex(unsigned int value, int width)
{
    return QString("%1")
        .arg(value, width, 16, QChar('0'))
        .toUpper();
}

MemoryModel::MemoryModel(
    const EmulatorController* controller,
    QObject* parent
    ): m_controller(controller), QAbstractTableModel(parent)
{}

int MemoryModel::rowCount(const QModelIndex& parent) const
{
    return parent.isValid() ? 0 : MEMORY_SIZE / BYTES_PER_ROW;
}

int MemoryModel::columnCount(const QModelIndex& parent) const
{
    return parent.isValid() ? 0 : BYTES_PER_ROW + 1;
}

QVariant MemoryModel::data(
    const QModelIndex& index,
    int role
    ) const
{
    if(!index.isValid())
        return {};

    if(role == Qt::TextAlignmentRole)
        return Qt::AlignCenter;

    if(role != Qt::DisplayRole)
        return {};

    const int row = index.row();
    const int column = index.column();

    if(column == 0)
        return toHex(row * BYTES_PER_ROW, 4);

    const int address = row * BYTES_PER_ROW + (column - 1);

    const CHIP8& chip8 = m_controller->state();

    return toHex(chip8.memory[address], 2);
}

QVariant MemoryModel::headerData(
    int section,
    Qt::Orientation orientation,
    int role
    ) const
{
    if(role != Qt::DisplayRole || orientation != Qt::Horizontal)
        return {};

    if(section == 0)
        return "Address";

    return toHex(section - 1, 2);
}

void MemoryModel::refresh()
{
    emit dataChanged(
        index(0, 1),
        index(rowCount() - 1, BYTES_PER_ROW),
        {Qt::DisplayRole}
        );
}