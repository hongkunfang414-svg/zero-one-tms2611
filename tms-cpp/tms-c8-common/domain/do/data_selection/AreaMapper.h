#ifndef _AREA_MAPPER_H_
#define _AREA_MAPPER_H_

#include "stdafx.h"
#include "Mapper.h"
#include "domain/do/data_selection/AreaDO.h"

/*
 * 结果集 -> AreaDO 映射器
 * 照 arch-demo 的 UserMapper 写法：getString/getInt 读列 -> setXxx
 */
class AreaMapper : public Mapper<PtrAreaDO>
{
public:
    PtrAreaDO mapper(ResultSet* resultSet) const override
    {
        PtrAreaDO areaDO = std::make_shared<AreaDO>();
        areaDO->setAreaCode(resultSet->getString("area_code"));
        areaDO->setParentCode(resultSet->getString("parent_code"));
        areaDO->setAreaName(resultSet->getString("area_name"));
        // 子查询别名 sub_count
        areaDO->setSubCount(resultSet->getInt("sub_count"));
        return areaDO;
    }
};

#endif
