/*
 Copyright Zero One Star. All rights reserved.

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
#include "ContactCustomerService.h"

#include "dao/contactcustomer/ContactCustomerDAO.h"
#include "domain/do/contactcustomer/ContactCustomerDO.h"
#include "SimpleDateTimeFormat.h"

namespace
{
    uint64_t parseUserId(const std::string& userId)
    {
        if (userId.empty())
        {
            throw std::invalid_argument("user id is missing");
        }
        try
        {
            std::size_t parsed = 0;
            const uint64_t value = std::stoull(userId, &parsed);
            if (parsed != userId.size() || value == 0)
            {
                throw std::invalid_argument("user id is invalid");
            }
            return value;
        }
        catch (const std::invalid_argument&)
        {
            throw;
        }
        catch (const std::out_of_range&)
        {
            throw std::invalid_argument("user id is invalid");
        }
    }
}

std::string ContactCustomerService::submit(const ContactCustomerSubmitDTO::Wrapper& dto, const PayloadDTO& payload)
{
    if (!dto)
    {
        throw std::invalid_argument("request body is required");
    }

    const std::string error = dto->validate();
    if (!error.empty())
    {
        throw std::invalid_argument(error);
    }

    const uint64_t userId = parseUserId(payload.getId());

    ContactCustomerDO data;
    data.setContactName(dto->name.getValue(""));
    data.setContactPhone(dto->phone.getValue(""));
    data.setContactContent(dto->content.getValue(""));
    data.setCreateUserId(userId);
    data.setCreateUserName(payload.getUsername());
    data.setCreateUserType(payload.getUserType());
    data.setCreateUserTypeDesc(payload.getUserTypeDesc());

    const std::string now = SimpleDateTimeFormat::format();
    data.setCreateTime(now);
    data.setUpdateTime(now);

    ContactCustomerDAO dao;
    const uint64_t contactId = dao.insertOne(data);
    if (contactId == 0)
    {
        throw std::runtime_error("contact customer insert failed");
    }
    return std::to_string(contactId);
}
