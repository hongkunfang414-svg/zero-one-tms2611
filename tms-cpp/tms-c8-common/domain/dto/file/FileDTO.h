#pragma once

#ifndef _FILEDTO_H_
#define _FILEDTO_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class FileOnlyDTO : public oatpp::DTO
{
    DTO_INIT(FileOnlyDTO, DTO);
    API_DTO_FIELD_REQUIRE(oatpp::swagger::Binary, file, ZH_WORDS_GETTER("file.field.file"), true);
};

class FileUploadDTO : public FileOnlyDTO
{
    DTO_INIT(FileUploadDTO, FileOnlyDTO);
    API_DTO_FIELD_REQUIRE(Int32, folderType, ZH_WORDS_GETTER("file.field.folderType"), true);
};

class FileUploadResultDTO : public oatpp::DTO
{
    DTO_INIT(FileUploadResultDTO, DTO);
	//唯一标识
    API_DTO_FIELD_REQUIRE(String, fileId, ZH_WORDS_GETTER("file.field.fileId"), true);
	//文件key
    API_DTO_FIELD_REQUIRE(String, fileKey, ZH_WORDS_GETTER("file.field.fileKey"), true);
	//文件名称
    API_DTO_FIELD_REQUIRE(String, fileName, ZH_WORDS_GETTER("file.field.fileName"), true);
	//文件大小
    API_DTO_FIELD_REQUIRE(Int32, fileSize, ZH_WORDS_GETTER("file.field.fileSize"), true);
	//文件类型
    API_DTO_FIELD_REQUIRE(String, fileType, ZH_WORDS_GETTER("file.field.fileType"), true);
	//文件夹类型
    API_DTO_FIELD_REQUIRE(Int32, folderType, ZH_WORDS_GETTER("file.field.folderType"), true);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_FILEDTO_H_
