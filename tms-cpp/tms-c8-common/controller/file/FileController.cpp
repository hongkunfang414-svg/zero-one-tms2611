
#include "stdafx.h"
#include <iostream>
#include "FileController.h"

FileUploadJsonVO::Wrapper FileController::execUploadFile(
    std::shared_ptr<oatpp::web::protocol::http::incoming::Request> request)
{
    return {};
}

std::shared_ptr<FileController::OutgoingResponse> FileController::execDownloadFile(const String& fileKey,
    const std::shared_ptr<CustomerAuthorizeObject>& authObject)
{
    return {};
}

StringJsonVO::Wrapper FileController::execQueryFileUrl(const String &fileKey)
{
    // TODO: query t_file by fileKey and compose the nginx URL later
    auto vo = StringJsonVO::createShared();
    // Mock URL composed with the nginx prefix
    vo->data = "http://127.0.0.1:8088/" + fileKey;
    return vo;
}