#include "config.h"

#include <QDir>
#include <QCoreApplication>

Config& Config::GetInstance()
{
    static Config config;
    return config;
}

Config::~Config()
{
    if (m_pSettings)
    {
        m_pSettings->sync();
    }
}

void Config::SetValue(const QString& strGroup, const QString& strKey, const QString& strValue) const
{
    if (m_pSettings)
    {
        m_pSettings->beginGroup(strGroup);
        m_pSettings->setValue(strKey, strValue);
        m_pSettings->endGroup();
    }
}

QVariant Config::GetValue(const QString& strGroup, const QString& strKey, const QVariant& defaultValue) const
{
    QVariant value = QVariant();

    if (m_pSettings)
    {
        m_pSettings->beginGroup(strGroup);
        value = m_pSettings->value(strKey, defaultValue);
        m_pSettings->endGroup();
    }

    return value;
}

void Config::RemoveGroup(const QString& strGroup) const
{
    if (m_pSettings)
    {
        m_pSettings->remove(strGroup);
    }
}

bool Config::Contains(const QString& strGroup, const QString& strKey) const
{
    bool bIsExists = false;

    if (m_pSettings)
    {
        m_pSettings->beginGroup(strGroup);
        bIsExists = m_pSettings->contains(strKey);
        m_pSettings->endGroup();
    }

    return bIsExists;
}

Config::Config()
{
    QString strConfigFilePath = QCoreApplication::applicationDirPath() + QDir::separator() + "config.ini";
    m_pSettings = new QSettings(strConfigFilePath, QSettings::IniFormat);
}
