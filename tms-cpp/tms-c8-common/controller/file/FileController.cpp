
#include "stdafx.h"
#include <iostream>
#include "FileController.h"
#include "service/file/FileService.h"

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
    auto result = StringJsonVO::createShared();
    try
    {
        return FileService().queryFileUrl(fileKey.getValue(""));
    }
    catch (const std::invalid_argument& e)
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = e.what();
        return result;
    }
    catch (const std::runtime_error& e)
    {
        result->init(nullptr, RS_FAIL);
        result->message = e.what();
        return result;
    }
    catch (const std::exception& e)
    {
        result->init(nullptr, RS_SERVER_ERROR);
        result->message = e.what();
        return result;
    }
}