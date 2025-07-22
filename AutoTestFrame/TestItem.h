#ifndef TESTITEM_H
#define TESTITEM_H

#include <QString>

enum ETestItem {
    EKEY_TESTITEM,
    EKILL_TESTITEM
};

// EKEY_TESTITEM  警惕 睡眠时间
// EKILL_TESTITEM 应用程序 信号值

struct STestItem
{
    ETestItem eTestItem;
    QString strTestItem;
    int iValue;

    STestItem()
    {
        eTestItem = EKEY_TESTITEM;
        strTestItem = "";
        iValue = -1;
    }

    STestItem(ETestItem eTestItem, QString strTestItem, int iValue)
    {
        this->eTestItem = eTestItem;
        this->strTestItem = strTestItem;
        this->iValue = iValue;
    }
};

unsigned short HEAD_TOTAL_LENGTH = 4;
unsigned short DMI_TO_PC = 0x7f2;
unsigned short PC_TO_DMI = 0x7f1;

#endif   // TESTITEM_H
