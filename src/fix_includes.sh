#!/bin/bash

# Fix includes in all header files
find . -name "*.h" -type f -exec sed -i '
    s|#include "clsBankClient.h"|#include "../../logic/mainClasses/clsBankClient.h"|g
    s|#include "clsUser.h"|#include "../../logic/mainClasses/clsUser.h"|g
    s|#include "clsScreen.h"|#include "../main/clsScreen.h"|g
    s|#include "clsInputValidate.h"|#include "../../logic/utilsLib/clsInputValidate.h"|g
    s|#include "clsString.h"|#include "../../logic/utilsLib/clsString.h"|g
    s|#include "Global.h"|#include "../../logic/mainClasses/Global.h"|g
    s|#include "clsPerson.h"|#include "../../logic/mainClasses/clsPerson.h"|g
    s|#include "clsDate.h"|#include "../../logic/utilsLib/clsDate.h"|g
    s|#include "clsPeriod.h"|#include "../../logic/utilsLib/clsPeriod.h"|g
    s|#include "clsUtil.h"|#include "../../logic/utilsLib/clsUtil.h"|g
' {} \;