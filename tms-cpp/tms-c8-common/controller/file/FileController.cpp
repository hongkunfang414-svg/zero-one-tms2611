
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
