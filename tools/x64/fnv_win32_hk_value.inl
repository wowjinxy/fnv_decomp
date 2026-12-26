// Native Win32 hkDataObject::Value. Vector widths are float counts.
// These getters borrow storage; ownership decisions belong to the caller.
// @fnv 0x00dba9a0
const float* S_00dba990::asVector(int count) const
{
    return m_pFlagTarget->v14(m_arg, count);
}

// @fnv 0x00dba9c0
const char* S_00dba990::asString() const
{
    return m_pFlagTarget->v11(m_arg);
}

// @fnv 0x00dbaa90
void S_00dba990::setInt64(__int64 value)
{
    m_pFlagTarget->v16(m_arg, value);
}

// @fnv 0x00dbaab0
void S_00dba990::setReal(float value)
{
    m_pFlagTarget->v19(m_arg, value);
}

// @fnv 0x00dbab10
void S_00dba990::setVector(const float* data, int count)
{
    m_pFlagTarget->v17(m_arg, data, count);
}

// @fnv 0x00dbab30
void S_00dba990::setString(const char* text)
{
    m_pFlagTarget->v20(m_arg, text);
}
