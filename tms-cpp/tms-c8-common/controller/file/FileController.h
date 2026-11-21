#pragma once

#ifndef _FILE_CONTROLLER_
#define _FILE_CONTROLLER_


#include "domain/vo/file/FileVO.h"
#include "domain/vo/BaseJsonVO.h"
#include "ApiHelper.h"
#include "ServerInfo.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("file.tags.t1")

class FileController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(FileController);
public:
	//定义文件上传接口
    API_DEF_ENDPOINT_INFO_FILE_AUTH(ZH_WORDS_GETTER("file.uploadFile.summary"), uploadFile,
        FileUploadDTO::Wrapper, FileUploadJsonVO::Wrapper, API_TAG);
    API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/file/uploadFile", uploadFile,
        REQUEST(std::shared_ptr<IncomingRequest>, request), execUploadFile(request));

	//定义文件下载接口
    ENDPOINT_INFO(downloadFile)
    {
        API_DEF_ADD_TITLE(ZH_WORDS_GETTER("file.downloadFile.summary"));
        API_DEF_ADD_TAG(API_TAG);
        API_DEF_ADD_AUTH();
        API_DEF_ADD_QUERY_PARAMS(String, "fileKey", ZH_WORDS_GETTER("file.field.fileKey"), "", true);
        info->addResponse<oatpp::swagger::Binary>(Status::CODE_200, "application/octet-stream");
    }
    API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/file/downloadFile", downloadFile,
        QUERY(String, fileKey), return execDownloadFile(fileKey, authObject););

private:
    FileUploadJsonVO::Wrapper execUploadFile(std::shared_ptr<IncomingRequest> request);
    std::shared_ptr<OutgoingResponse> execDownloadFile(const String& fileKey,
        const std::shared_ptr<CustomerAuthorizeObject>& authObject);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_FILE_CONTROLLER_
