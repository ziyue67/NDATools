#include "inputvaildator.h"

// 端口数值校验函数：验证整数端口号是否在有效范围内
InputValidator::ValidationResult InputValidator::validatorIPAddress(const QString& ipAddress)
{
    return ValidationResult(true);
}

// 端口字符串校验函数：将字符串转换为整数后调用数值校验
InputValidator::ValidationResult InputValidator::validatorPort(int port)
{
    return ValidationResult(true);
}

// 主机名校验函数：验证输入是否符合FRC标准的主机名格式
InputValidator::ValidationResult InputValidator::validatorPort(const QString& portStr)
{
    int port = portStr.toInt();
    return ValidationResult(port);
}
// 网络地址校验函数：尝试按IP地址校验，失败则按主机名校验
InputValidator::ValidationResult InputValidator::validatorHostname(const QString& hostname)
{
    return ValidationResult(true);
}
// 网络地址校验函数：尝试按IP地址校验，失败则按主机名校验
InputValidator::ValidationResult InputValidator::validatorNetworkAddress(const QString& address)
{
    return ValidationResult(false,"无效的网络地址(不是有效IP 也不是有效的主机名)");
}
// 文件路径校验函数：验证文件路径格式，可选检查文件是否存在
InputValidator::ValidationResult InputValidator::validatorFilePath(const QString& filePath, bool mustExist)
{
    return ValidationResult(true);
}
// 非空字符串校验函数：验证字符串不为空且不仅包含空白字符
InputValidator::ValidationResult InputValidator::validatorNonEmptyString(const QString& str, const QString& fieldName)
{
    return ValidationResult(true);
}
// 字符串长度区间校验函数：验证字符串长度是否在指定范围内（闭区间）
InputValidator::ValidationResult InputValidator::validatorStringLength(const QString& str, int minLength, int maxLength, const QString& fieldName)
{
    return ValidationResult(true);
}
// 数值范围校验函数：验证整数是否在指定范围内（闭区间）
InputValidator::ValidationResult InputValidator::validatorNumberRange(int value, int minValue, int maxValue, const QString& fieldName)
{
    return ValidationResult(true);
}
// 十六进制字符串校验函数：验证字符串是否为有效的十六进制格式
InputValidator::ValidationResult InputValidator::validatorHexString(const QString& hexStr)
{
    return ValidationResult(true);
}
// Base64字符串校验函数：验证字符串是否符合Base64编码格式
InputValidator::ValidationResult InputValidator::validatorBase64String(const QString& base64Str)
{
    return ValidationResult(true);
}
