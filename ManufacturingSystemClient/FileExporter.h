#pragma once
#include "DataManager.h"
#include <vector>

class CFileExporter
{
public:
    bool ExportToCSV(CListCtrl* pBasketList, CString& out_filePath);
};