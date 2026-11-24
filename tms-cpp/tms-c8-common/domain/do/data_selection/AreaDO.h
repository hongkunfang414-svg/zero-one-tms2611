#ifndef _AREA_DO_H_
#define _AREA_DO_H_

#include "stdafx.h"
#include "BaseDO.h"

using namespace std;

/*
 * 地区 DO —— 对应 t_area
 * 用于「获取指定地区子级地区名称列表」接口（不分页）
 *
 * 表字段（zo_tms.t_area）：
 *   area_code   int unsigned  PK  地区编码
 *   parent_code int unsigned       父级编码（0=顶级）
 *   area_name   varchar(20)        地区名称
 *   full_name   varchar(50)        地区全称
 *   depth       tinyint unsigned   层级 1省 2市 3县区
 *
 * subCount 不是表字段，是 DAO 里子查询统计出来的「直接子级个数」。
 */
class AreaDO : public BaseDO
{
public:
    MYSQL_SYNTHESIZE(string, areaCode, AreaCode);
    MYSQL_SYNTHESIZE(string, parentCode, ParentCode);
    MYSQL_SYNTHESIZE(string, areaName, AreaName);
    // 直接子级个数（由子查询 COUNT 填充，非表列；只在构造函数里不注册映射）
    MYSQL_SYNTHESIZE(int, subCount, SubCount);

    AreaDO() : BaseDO("t_area")
    {
        // 手写 SQL 场景只用到列名映射；subCount 无对应列，不注册
        MYSQL_ADD_FIELD("area_code", "s", areaCode);
        MYSQL_ADD_FIELD("parent_code", "s", parentCode);
        MYSQL_ADD_FIELD("area_name", "s", areaName);
    }
};

typedef std::shared_ptr<AreaDO> PtrAreaDO;

#endif
