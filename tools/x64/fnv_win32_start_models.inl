// @fnv 0x00457be0
void TES::InitModelsToLoad(int mode)
{
    unsigned count = 0;
    const auto firstX = iCurrentGridX - (static_cast<unsigned>(*g_011c63cc.Int()) >> 1);
    const auto firstY = iCurrentGridY - (static_cast<unsigned>(*g_011c63cc.Int()) >> 1);
    for (unsigned x = 0; x < static_cast<unsigned>(*g_011c63cc.Int()); ++x)
        for (unsigned y = 0; y < static_cast<unsigned>(*g_011c63cc.Int()); ++y)
        {
            // 4BA490 returns the slot, not its cell.
            if ((mode == 0 && pGridCellA->IsOutdoorCell(x, y)) ||
                (mode == 1 && pGridCellA->Get(x, y)))
                continue;
            if (!GetParentWorldSpace())
                continue;
            const int cx = static_cast<int>(firstX + x), cy = static_cast<int>(firstY + y);
            auto* cell = pWorldSpace->LoadExteriorCell(cx, cy);
            if (!cell)
                cell = ::g_dataHandler->GetCellAtGridPosition(cx, cy, GetParentWorldSpace(), true);
            if (cell && cell->cCellState != 3)
                for (auto* node = &cell->references; node; node = node->m_pkNext)
                    if (node->m_item)
                        ++count;
        }
    if (count)
        RefreshWorldState(true, pWorldSpace, false);
}
