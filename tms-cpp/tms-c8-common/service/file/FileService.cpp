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
#include "FileService.h"
#include "dao/file/FileDAO.h"
#include "YamlHelper.h"
#include <stdexcept>

namespace
{
	// Resolve the nginx server address of the FastDFS file server, cached after first read
	const std::string& resolveNginxServer()
	{
		static const std::string nginxServer = []()
		{
			try
			{
				YAML::Node config = YAML::LoadFile("./conf/third-services.yaml");
				const std::string server = YamlHelper().getString(&config, "fastdfs.nginx-servers");
				if (!server.empty())
				{
					return server;
				}
			}
			catch (const std::exception&)
			{
				// fall through to the local default
			}
			return std::string("127.0.0.1:8088");
		}();
		return nginxServer;
	}
}

StringJsonVO::Wrapper FileService::queryFileUrl(const std::string& fileKey)
{
	if (fileKey.empty())
	{
		throw std::invalid_argument("fileKey is required");
	}
	FileDAO dao;
	const PtrFileDO file = dao.selectByFileKey(fileKey);
	if (!file)
	{
		throw std::runtime_error("file not found");
	}
	auto vo = StringJsonVO::createShared();
	vo->data = "http://" + resolveNginxServer() + "/" + fileKey;
	return vo;
}
