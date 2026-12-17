#include "RegisterModel.h"
#include "EmulatorController.h"
#include "core.h" // chip8-emulator/core.h

#include <QString>

QString hexValue(unsigned int value, int digits)
{
    return QStringLiteral("0x") +
           QString::number(value, 16)
               .rightJustified(digits, QChar('0'))
               .toUpper();
}

RegisterModel::RegisterModel(
    const EmulatorController* controller,
    QObject* parent
    )
    : QAbstractTableModel(parent),
    m_controller(controller)
{
}

int RegisterModel::rowCount(const QModelIndex& parent) const
{
    return parent.isValid() ? 0 : 21;
}


int RegisterModel::columnCount(const QModelIndex& parent) const
{
    return parent.isValid() ? 0 : 2;
}

QVariant RegisterModel::data(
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

    const CHIP8& chip8 = m_controller->state();

    const int row = index.row();
    const int column = index.column();

    if(row < REGISTERS_SIZE)
    {
        if(column == 0)
            return QString("V%1").arg(row, 0, REGISTERS_SIZE).toUpper();

        return hexValue(chip8.registers[row], 2);
    }

    if(column == 0)
    {
        switch(row)
        {
            case 16: return "PC";
            case 17: return "I";
            case 18: return "SP";
            case 19: return "Delay";
            case 20: return "Sound";
            default: return {};
        }
    }

    switch(row)
    {
        case 16: return hexValue(chip8.pc, 4);
        case 17: return hexValue(chip8.ir, 4);
        case 18: return chip8.sp;
        case 19: return chip8.delay_timer;
        case 20: return chip8.sound_timer;
        default: return {};
    }
}

QVariant RegisterModel::headerData(
    int section,
    Qt::Orientation orientation,
    int role
    ) const
{
    if(role != Qt::DisplayRole || orientation != Qt::Horizontal)
    {
        return {};
    }

    if(section == 0)
        return "Register";

    if(section == 1)
        return "Value";

    return {};
}

void RegisterModel::refresh()
{
    emit dataChanged(
        index(0, 1),
        index(20, 1)
        );
}