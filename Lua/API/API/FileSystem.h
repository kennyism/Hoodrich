#pragma once
#include "../API.h"
#include "../../../Util/FileSystem.h"

LUA_FUNCTION(FS_Write) {
    const char* szPath = L->CheckString(1);
    const char* szData = L->CheckString(2);
    L->CheckType(3, LUATYPE_Bool);
    bool bAppend = L->GetBool(3);

    std::string strData(szData);
    bool bSuccess = FileSystem::WriteFile(szPath, strData, bAppend);
    L->PushBool(bSuccess);
    return 1;
}

LUA_FUNCTION(FS_Read) {
    const char* szPath = L->CheckString(1);
    std::string strContent;

    if (FileSystem::ReadFile(szPath, strContent)) {
        L->PushString(strContent.c_str());
    } else {
        L->PushNil();
    }
    return 1;
}

LUA_FUNCTION(FS_CreateDirectory) {
    const char* szPath = L->CheckString(1);
    bool bSuccess = FileSystem::_CreateDirectory(szPath);
    L->PushBool(bSuccess);
    return 1;
}

LUA_FUNCTION(FS_Find) {
    const char* szPath = L->CheckString(1);
    
    std::vector<std::string> vecFiles;
    std::vector<std::string> vecDirectories;

    if (FileSystem::Find(szPath, vecFiles, vecDirectories)) {
        L->CreateTable();
        int iIndex = 1;
        for (const auto& strFile : vecFiles) {
            L->PushNumber(iIndex++);
            L->PushString(strFile.c_str());
            L->SetTable(-3);
        }

        L->CreateTable();
        iIndex = 1;
        for (const auto& strDir : vecDirectories) {
            L->PushNumber(iIndex++);
            L->PushString(strDir.c_str());
            L->SetTable(-3);
        }
        
        return 2;
    } else {
        L->PushNil();
        L->PushNil();
        return 2;
    }
}

LUA_FUNCTION(FS_Exists) {
    const char* szPath = L->CheckString(1);
    L->PushBool(FileSystem::Exists(szPath));
    return 1;
}

LUA_FUNCTION(FS_Delete) {
    const char* szPath = L->CheckString(1);
    L->PushBool(FileSystem::Delete(szPath));
    return 1;
}

LUA_FUNCTION(FS_IsDir) {
    const char* szPath = L->CheckString(1);
    L->PushBool(FileSystem::IsDir(szPath));
    return 1;
}