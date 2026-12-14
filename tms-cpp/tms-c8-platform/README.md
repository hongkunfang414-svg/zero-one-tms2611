# C8 平台服务

## 订单查询与录单选项

四个查询接口均为 GET，路径前缀为 `/app/platform/order/`。在 Swagger 中使用本地测试环境签发的员工令牌。业务查询从已验证身份确定企业，客户端传入的企业参数不改变查询范围。

| 接口 | 客户端输入 | 成功时从 `data` 读取 |
| --- | --- | --- |
| `query-business-types` | 无 | 业务类型数组。展示 `businessTypeName`，选择后使用 `businessTypeIdText` |
| `query-cabinet-types` | 无 | 柜型数组。展示 `cabinetName`，选择后使用 `cabinetIdText` |
| `query-goods` | `goodsKeyword`、`pageIndex`、`pageSize` | `rows` 下的 `goodsIdText`、`goodsName` 和 `goodsType`。回填后保留已输入的数量和单位 |
| `query-all` | `orderKeyword`、`transportTypes`、`statuses`、`createdDate` 及分页参数 | `rows` 中的订单卡片。用 `orderIdText` 跳转详情，用 `shipperShortName` 展示货主 |

前两项和货物查询供具有查询、新增或编辑订单权限的员工使用。列表要求订单查询权限。企业管理员沿用服务的管理员判断。

### 从订单搜索到详情

请求 `GET /app/platform/order/query-all?orderKeyword=ORD&statuses=30,50&pageIndex=1&pageSize=10` 可查询订单号或货主简称中含有 ORD，且状态为运输中或已完成的订单。关键词有中文或特殊字符时，用 `URLSearchParams` 编码一次。页码从 1 起，每页 1 至 100 条。多选值使用半角逗号，日期为单日 `yyyy-MM-dd`。筛选变化时重置到第一页。

- 状态名优先使用 `statusName`。服务的默认值中，10 为待运输，30 为运输中，50 为已完成，90 为已取消。`dispatcherName` 是调度员姓名，`scheduleFlag` 为 1 表示已指派司机，0 表示未指派。旧服务缺少该字段时，页面显示待确认。
- 旧移动端的 `keywords` 和 `status` 分别兼容 `orderKeyword` 与 `statuses`。新代码使用标准名。新旧参数同时传入且值冲突时返回 HTTP 400 和业务码 9995。
- 数字 ID 字段保留。JavaScript 通过 `orderIdText` 读取十进制原值，再用 `new URLSearchParams({ orderId: row.orderIdText })` 传给 `query-one`。请勿先转成 `Number`。旧版本无文本字段时，使用能保留大整数的 JSON 解析器。
- HTTP 200 时检查业务码，10000 表示成功，401 表示缺少有效凭据。HTTP 403 表示无权限。HTTP 500 和业务码 9994 表示服务处理出错。正常空页的 `rows` 是空数组。

### 本地验收

在 Windows 上以 CMake、MSVC 和 Ninja 构建服务。文档模式设置 `_RELEASE_DOC_=1` 用于核对示例，业务模式需单独配置构建目录并连接测试 MySQL。修改 DTO 或词典后重新运行 CMake 配置，确认运行目录中的 `zh-dict.yaml` 已更新。访问本地服务的 `/swagger/ui` 或导入 `/api-docs/oas-3.0.0.json`。

联调时可用两家企业的测试数据分别验证可见范围。给同一调度员准备两条派单状态不同的记录，确认筛选条件、货主、状态与派单标志。另选一条超出 JavaScript 安全整数范围的订单，对比列表文本 ID 和详情查询结果。

相关实现见 [控制器](controller/order/OrderLookupController.cpp)、[业务层](service/order/OrderLookupService.cpp) 和 [数据查询](dao/order/OrderLookupDAO.cpp)。

## 目录结构说明
> `tms-c8-platform`
>
> > `conf` -- Windows平台需要的配置文件
> >
> > `controller` -- `MVC`中Controller实现，用于接收用户请求
> >
> > `service` -- 业务逻辑服务层
> >
> > `dao` -- 数据库访问层
> >
> > `domain`  -- 领域模型实体
> >
> > `CMakeLists.txt` -- `Cmake`跨平台编译配置文件
> >
> > `Macros.h` -- 通用宏定义
> >
> > `ServerInfo.h` -- 服务器信息缓存单例
> >
> > `stdafx.h` -- 预编译标头文件
> >
> > `main.cpp` -- 程序入口
> >
> > `public.pem` -- `RSA`公钥
> >
> > `zh-dict.yaml` -- 中文词典配置
> >
> > `docker-compose.yml` -- Docker服务编排配置
> >
> > `Dockerfile` -- Docker镜像构建配置

## 各层命名规范

- `Controller/Service/DAO` 层方法命名规约
  - 获取单个对象的方法用 `query/get/select` 做前缀。
  - 获取多个对象的方法用 `query/list/select` 做前缀。
  - 获取统计值的方法用 `count/count/count` 做前缀。
  - 插入的方法用 `add/save/insert` 做前缀。
  - 删除的方法用 `remove/remove/delete` 做前缀。
  - 修改的方法用 `modify/update/update` 做前缀。
  - `Controller`执行逻辑处理方法使用`exec`作前缀。
    - 如接口端点方法名称为`queryByName`，对应的执行方法名则为`execQueryByName`。
  - `API`请求路径命名，前缀（如：功能模块名称）+ 功能名称（多个单词使用-连接），比如下面的示例：
    - `/sys/query-by-name`、`/user/add-user`、`/user/modify-password`。
- 领域模型命名规约
  - DO：`xxxDO`，`xxx` 即为数据表名。
  - DTO：`xxxDTO`，`xxx` 为业务领域相关的名称。
  - Query：`xxxQuery`，`xxx`为业务领域相关的名称。
  - VO：`xxxVO`，`xxx` 一般为网页名称。
  - `POJO` 是 `DO/DTO/BO/VO/Query` 的统称，禁止命名成 `xxxPOJO`。