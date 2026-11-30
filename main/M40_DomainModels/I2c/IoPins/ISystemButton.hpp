#pragma once

#include "../../../M90_Utilities/Dirty/Dirty.hpp"

namespace M40::I2c
{
    class ISystemButton
    {
    public:
        virtual ~ISystemButton() = default;

        virtual void UpdateInput() = 0;
        
        virtual bool GetState() const = 0;

        virtual M90::Dirty::Dirty& GetStateDirty() = 0;
    };
}
