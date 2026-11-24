/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/24 15:40:00

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#include "stdafx.h"
#include "FileDAO.h"
#include "FileMapper.h"

PtrFileDO FileDAO::selectByFileKey(const std::string& fileKey)
{
	SqlParams params;
	// Explicit column list, no SELECT *
	std::string sql = "SELECT file_id, file_key FROM t_file WHERE file_key = ?";
	SQLPARAMS_PUSH(params, "s", std::string, fileKey);
	return sqlSession->executeQueryOne<PtrFileDO>(sql, FileMapper(), params);
}
