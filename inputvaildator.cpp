#include "inputvaildator.h"

#ifdef _MSC_VER
#pragma execution_character_set("utf-8");
#endif // _MSC_VER
#include <QFileInfo>
#include <QUrl>

// 端口数值校验函数：验证整数端口号是否在有效范围内 定义在ipv4是否静态 有效ip168.1.1
const QRegularExpression InputValidator::ipv4Regex(
    "^(?:(?:25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\\.){3}(?:25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$"
);
// 端口数值校验函数：验证整数端口号是否在有效范围内 定义在ipv6是否静态 有效ipAA22:BB11:1122:CDEF:1234:AA99:7654:7410
const QRegularExpression InputValidator::ipv6Regex(
    "^(?:[0-9a-fA-F]{1,4}:){7}[0-9a-fA-F]{1,4}$|^::1$|^::$"

);
// 端口数值校验函数：验证整数端口号是否在有效范围内 定义在hostname是否静态 有效ipwww.baidu.com，good.com，www.good.co.uk
const QRegularExpression InputValidator::hostnameRegex(
    "^(?:[a-zA-Z0-9](?:[a-zA-Z0-9-]{0,61}[a-zA-Z0-9])?(?:\\.[a-zA-Z0-9](?:[a-zA-Z0-9-]{0,61}[a-zA-Z0-9])?)*)$"
);
// 端口数值校验函数：验证整数端口号是否在有效范围内 定义在hexRegex是否静态 有效ip0-9 a-f
const QRegularExpression InputValidator::hexRegex(
    "^[0-9a-fA-F]+$"
);
// 端口数值校验函数：验证整数端口号是否在有效范围内 定义在base64Regex是否静态 有效ipBase64编码格式
const QRegularExpression InputValidator::base64Regex(
    "^[A-Za-z0-9+/]*={0,2}$"
);



// 端口数值校验函数：验证整数端口号是否在有效范围内
InputValidator::ValidationResult InputValidator::validatorIPAddress(const QString& ipAddress)
{

	// 第一层检查判断输入字符串是否为空
    if (ipAddress.isEmpty()) {
        return ValidationResult(false, "IP地址不能为空");
    }
	// 第二层检查使用Qt的QHostAddress类尝试解析IP地址
    QHostAddress address(ipAddress);
    if (address.isNull()) {
		return ValidationResult(false, "IP地址格式无效");
    }
	//第三层检查验证解析出的地址协议类型是否为：IPv4 IPv6
    if(address.protocol() !=QAbstractSocket::IPv4Protocol
        &&address.protocol() !=QAbstractSocket::IPv6Protocol
	) {
		return ValidationResult(false, "不支持的IP地址类型");
	}
	// 所有检查通过返回校验成功结果
    return ValidationResult(true);
}

// 端口字符串校验函数：将字符串转换为整数后调用数值校验
InputValidator::ValidationResult InputValidator::validatorPort(int port)
{
	//判断端口号是否在有效范围内（1-65535）
    if (port < 1 || port>65535) {
        return ValidationResult(false, "端口号必须在1-65535范围内");
    }
    return ValidationResult(true);
}

// 主机名校验函数：验证输入是否符合FRC标准的主机名格式
InputValidator::ValidationResult InputValidator::validatorPort(const QString& portStr)
{
	// 第一层检查判断输入字符串是否为空
    if (portStr.isEmpty()) {
        return ValidationResult(false, "端口号不能为空");
    }
	// 第二层检查尝试将字符串转换为整数
    bool ok;
    int port = portStr.toInt(&ok);
    if (!ok) {
		return ValidationResult(false, "端口号必须是数字");
    }
    return ValidationResult(port);
}
// 网络地址校验函数：尝试按IP地址校验，失败则按主机名校验
InputValidator::ValidationResult InputValidator::validatorHostname(const QString& hostname)
{
	// 第一层检查：判断输入字符串是否为空
    if (hostname.isEmpty()) {
		return ValidationResult(false, "主机名不能为空");
    }
	//验证主机名总长度是否超过253个字符
    if(hostname.length()>253){
        return ValidationResult(false, "主机名长度不能超过255个字符");
    }
	//使用预编译的正则表达式验证主机名的字符
    if(!hostnameRegex.match(hostname).hasMatch()){
        return ValidationResult(false,"主机名格式无效");
    }
    return ValidationResult(true);
}
// 网络地址校验函数：尝试按IP地址校验，失败则按主机名校验
InputValidator::ValidationResult InputValidator::validatorNetworkAddress(const QString& address)
{
	// 第一层检查判断输入字符串是否为空
    if (address.isEmpty()) {
		return ValidationResult(false, "网络地址不能为空");
    }

	// 第二层检查尝试按IP地址格式进行检验
    ValidationResult ipResult = validatorIPAddress(address);
    if (ipResult.isValid) {
        return ipResult;
    }
	// 第三层检查IP校验失败后尝试按主机名格式进行检验
    ValidationResult hostnameResult = validatorHostname(address);
    if (hostnameResult.isValid) {
		return hostnameResult;
    }

    return ValidationResult(false,"无效的网络地址(不是有效IP 也不是有效的主机名)");
}
// 文件路径校验函数：验证文件路径格式，可选检查文件是否存在
InputValidator::ValidationResult InputValidator::validatorFilePath(const QString& filePath, bool mustExist)
{

	// 第一层检查：判断输入文件路径字符串是否为空
    if (filePath.isEmpty()) {
		return ValidationResult(false, "文件路径不能为空"); 
    }
	//第二层处理：创建QFileInfo对象用于文件信息查询
    QFileInfo fileInfo(filePath);

	//第三层检查：如果要求文件必须存在，则检查文件是否存在
    if(mustExist &&!fileInfo.exists()){
        return ValidationResult(false,"指定的文件不存在");
    }

	//第四层检查：如果要求文件必须存在，则检查路径是否为常规文件（而非目录或特殊文件）
    if(mustExist &&!fileInfo.isFile()){
		return ValidationResult(false, "指定的路径不是文件");
    }

    return ValidationResult(true);
}
// 非空字符串校验函数：验证字符串不为空且不仅包含空白字符
InputValidator::ValidationResult InputValidator::validatorNonEmptyString(const QString& str, const QString& fieldName)
{
	// 第一层检查：判断输入字符串是否为空
    if (str.isEmpty()) {
        return ValidationResult(false, QString("%1不能为空").arg(fieldName));
    }
	// 第二层检查：判断输入字符串是否仅包含空白字符
    if (str.trimmed().isEmpty()) {
        return ValidationResult(false, QString( "%1不能包含空白字符").arg(fieldName));
    }
    return ValidationResult(true);
}
// 字符串长度区间校验函数：验证字符串长度是否在指定范围内（闭区间）
InputValidator::ValidationResult InputValidator::validatorStringLength(const QString& str, int minLength, int maxLength, const QString& fieldName)
{
	// 获取输入字符串的长度（字符数，非字节数）
    int length = str.length();
	// 第一层检查：判断字符串长度是否小于最小值
    if (length < minLength) {
        return ValidationResult(false, QString("%1长度不能少于%2个字符").arg(fieldName).arg(minLength));
    }
	// 第二层检查：判断字符串长度是否大于最大值
    if (length < maxLength) {
        return ValidationResult(false, QString("%1长度不能超过%2个字符").arg(fieldName).arg(maxLength));
    }

    return ValidationResult(true);
}
// 数值范围校验函数：验证整数是否在指定范围内（闭区间）
InputValidator::ValidationResult InputValidator::validatorNumberRange(int value, int minValue, int maxValue, const QString& fieldName)
{
	// 第一层检查：判断数值是否小于最小值
    if (value<minValue) {
        return ValidationResult(false, QString("%1不能小于%2").arg(fieldName).arg(minValue));
    }
	// 第二层检查：判断数值是否大于最大值
    if (value > maxValue) {
        return ValidationResult(false, QString("%1不能大于%2").arg(fieldName).arg(maxValue));
    }
    return ValidationResult(true);
}
// 十六进制字符串校验函数：验证字符串是否为有效的十六进制格式
InputValidator::ValidationResult InputValidator::validatorHexString(const QString& hexStr)
{

	// 第一层检查：判断输入字符串是否为空
    if (hexStr.isEmpty()) {
		return ValidationResult(false, "十六进制字符串不能为空"); 
    }
	// 第二层检查：使用预编译的正则表达式验证十六进制字符串格式
    if (!hexRegex.match(hexStr).hasMatch()) {
		return ValidationResult(false, "十六进制字符串格式无效");
    }
	// 第三层检查：验证十六进制字符串长度是否为偶数
    if (hexStr.length() % 2 != 0) {
		return ValidationResult(false, "十六进制字符串长度必须为偶数");
    }

	// 所有检查通过返回校验成功结果
    return ValidationResult(true);
}
// Base64字符串校验函数：验证字符串是否符合Base64编码格式
InputValidator::ValidationResult InputValidator::validatorBase64String(const QString& base64Str)
{
	// 第一层检查：判断输入字符串是否为空
    if (base64Str.isEmpty()) {
		return ValidationResult(false, "Base64字符串不能为空");
    }
	// 第二层检查：使用预编译的正则表达式验证Base64字符串格式
    if (!base64Regex.match(base64Str).hasMatch()) {
		return ValidationResult(false, "Base64字符串格式无效");
    }
    if (base64Str.length() % 4 != 0) {
		return ValidationResult(false, "Base64字符串长度必须是4的倍数");
    }
    return ValidationResult(true);
}
