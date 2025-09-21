/**
 * @file    : config.h
 * @author  : wangdong (wangdong1328@163.com)
 * @brief   : 保存配置文件
 * @version : 0.1
 * @date    : 2025/9/9
 *
 * @copyright Copyright (c) 2025
 *
 **********************************************************
 *
 * @Attention   :
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version   <th>Author       <th>Description
 * <tr><td>2025-09-09 <td>1.0       <td>wangdong     <td>创建初始版本
 * </table>
 *
 */
#ifndef CONFIG_H
#define CONFIG_H
#include <QSettings>

class Config
{
public:
    ~Config();
    Config(const Config&) = delete;
    Config& operator=(const Config&) = delete;

    /**
     * @brief 获取实例
     *
     * @return 配置类的实例
     */
    static Config& GetInstance();

    /**
     * @brief SetValue : 设置值
     *
     * @param strGroup
     * @param strKey
     * @param strValue
     */
    void SetValue(const QString& strGroup, const QString& strKey, const QString& strValue) const;

    /**
     * @brief GetValue: 获取值
     *
     * @param strGroup
     * @param strKey
     * @param defaultValue
     * @return
     */
    QVariant GetValue(const QString& strGroup, const QString& strKey,
                      const QVariant& defaultValue = QVariant()) const;

    /**
     * @brief RemoveGroup : 移除组
     *
     * @param strGroup
     */
    void RemoveGroup(const QString& strGroup) const;

    /**
     * @brief Contains : 判断配置项是否存在
     *
     * @param strGroup
     * @param strKey
     * @return
     */
    bool Contains(const QString& strGroup, const QString& strKey) const;

private:
    Config();

private:
    // 配置类
    QSettings* m_pSettings { nullptr };
};


#endif //CONFIG_H
