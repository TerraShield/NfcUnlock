//
// THIS CODE AND INFORMATION IS PROVIDED "AS IS" WITHOUT WARRANTY OF
// ANY KIND, EITHER EXPRESSED OR IMPLIED, INCLUDING BUT NOT LIMITED TO
// THE IMPLIED WARRANTIES OF MERCHANTABILITY AND/OR FITNESS FOR A
// PARTICULAR PURPOSE.
//
// Copyright (c) Microsoft Corporation. All rights reserved.
//
// CSampleProvider implements ICredentialProvider, which is the main
// interface that LogonUI uses to decide which tiles to display.

#include <initguid.h>
#include "CSampleProvider.h"
#include "CSampleCredential.h"
#include "guid.h"

CSampleProvider::CSampleProvider() :
    _cRef(1),
    _credentials(nullptr),
    _credentialCount(0),
    _fRecreateEnumeratedCredentials(false),
    _cpus(CPUS_LOGON),
    _pCredProviderUserArray(nullptr)
{
    DllAddRef();
}

CSampleProvider::~CSampleProvider()
{
    _ReleaseEnumeratedCredentials();

    if (_pCredProviderUserArray != nullptr)
    {
        _pCredProviderUserArray->Release();
        _pCredProviderUserArray = nullptr;
    }

    DllRelease();
}

HRESULT CSampleProvider::SetUsageScenario(
    CREDENTIAL_PROVIDER_USAGE_SCENARIO cpus,
    DWORD /*dwFlags*/)
{
    switch (cpus)
    {
    case CPUS_LOGON:
    case CPUS_UNLOCK_WORKSTATION:
        _cpus = cpus;
        _fRecreateEnumeratedCredentials = true;
        return S_OK;

    case CPUS_CHANGE_PASSWORD:
    case CPUS_CREDUI:
        return E_NOTIMPL;

    default:
        return E_INVALIDARG;
    }
}

HRESULT CSampleProvider::SetSerialization(
    _In_ CREDENTIAL_PROVIDER_CREDENTIAL_SERIALIZATION const * /*pcpcs*/)
{
    return E_NOTIMPL;
}

HRESULT CSampleProvider::Advise(
    _In_ ICredentialProviderEvents * /*pcpe*/,
    _In_ UINT_PTR /*upAdviseContext*/)
{
    return E_NOTIMPL;
}

HRESULT CSampleProvider::UnAdvise()
{
    return E_NOTIMPL;
}

HRESULT CSampleProvider::GetFieldDescriptorCount(
    _Out_ DWORD *pdwCount)
{
    if (pdwCount == nullptr)
    {
        return E_INVALIDARG;
    }

    *pdwCount = SFI_NUM_FIELDS;
    return S_OK;
}

HRESULT CSampleProvider::GetFieldDescriptorAt(
    DWORD dwIndex,
    _Outptr_result_nullonfailure_ CREDENTIAL_PROVIDER_FIELD_DESCRIPTOR **ppcpfd)
{
    if (ppcpfd == nullptr)
    {
        return E_INVALIDARG;
    }

    *ppcpfd = nullptr;
    if (dwIndex >= SFI_NUM_FIELDS)
    {
        return E_INVALIDARG;
    }

    return FieldDescriptorCoAllocCopy(s_rgCredProvFieldDescriptors[dwIndex], ppcpfd);
}

HRESULT CSampleProvider::GetCredentialCount(
    _Out_ DWORD *pdwCount,
    _Out_ DWORD *pdwDefault,
    _Out_ BOOL *pbAutoLogonWithDefault)
{
    if (pdwCount == nullptr || pdwDefault == nullptr || pbAutoLogonWithDefault == nullptr)
    {
        return E_INVALIDARG;
    }

    *pdwCount = 0;
    *pdwDefault = CREDENTIAL_PROVIDER_NO_DEFAULT;
    *pbAutoLogonWithDefault = FALSE;

    if (_fRecreateEnumeratedCredentials)
    {
        _fRecreateEnumeratedCredentials = false;
        _ReleaseEnumeratedCredentials();

        const HRESULT hr = _CreateEnumeratedCredentials();
        if (FAILED(hr))
        {
            return hr;
        }
    }

    *pdwCount = _credentialCount;
    return S_OK;
}

HRESULT CSampleProvider::GetCredentialAt(
    DWORD dwIndex,
    _Outptr_result_nullonfailure_ ICredentialProviderCredential **ppcpc)
{
    if (ppcpc == nullptr)
    {
        return E_INVALIDARG;
    }

    *ppcpc = nullptr;
    if (dwIndex >= _credentialCount || _credentials == nullptr || _credentials[dwIndex] == nullptr)
    {
        return E_INVALIDARG;
    }

    return _credentials[dwIndex]->QueryInterface(IID_PPV_ARGS(ppcpc));
}

HRESULT CSampleProvider::SetUserArray(_In_ ICredentialProviderUserArray *users)
{
    if (users == nullptr)
    {
        return E_INVALIDARG;
    }

    if (_pCredProviderUserArray != nullptr)
    {
        _pCredProviderUserArray->Release();
    }

    _pCredProviderUserArray = users;
    _pCredProviderUserArray->AddRef();
    return S_OK;
}

HRESULT CSampleProvider::_CreateEnumeratedCredentials()
{
    switch (_cpus)
    {
    case CPUS_LOGON:
    case CPUS_UNLOCK_WORKSTATION:
        return _EnumerateCredentials();

    default:
        return E_NOTIMPL;
    }
}

void CSampleProvider::_ReleaseEnumeratedCredentials()
{
    if (_credentials != nullptr)
    {
        for (DWORD i = 0; i < _credentialCount; ++i)
        {
            if (_credentials[i] != nullptr)
            {
                _credentials[i]->Release();
                _credentials[i] = nullptr;
            }
        }

        CoTaskMemFree(_credentials);
        _credentials = nullptr;
    }

    _credentialCount = 0;
}

HRESULT CSampleProvider::_EnumerateCredentials()
{
    if (_pCredProviderUserArray == nullptr)
    {
        return E_UNEXPECTED;
    }

    DWORD userCount = 0;
    HRESULT hr = _pCredProviderUserArray->GetCount(&userCount);
    if (FAILED(hr))
    {
        return hr;
    }

    if (userCount == 0)
    {
        return S_OK;
    }

    _credentials = static_cast<CSampleCredential **>(
        CoTaskMemAlloc(sizeof(CSampleCredential *) * userCount));
    if (_credentials == nullptr)
    {
        return E_OUTOFMEMORY;
    }
    ZeroMemory(_credentials, sizeof(CSampleCredential *) * userCount);

    HRESULT firstFailure = S_OK;
    for (DWORD i = 0; i < userCount; ++i)
    {
        ICredentialProviderUser *credUser = nullptr;
        hr = _pCredProviderUserArray->GetAt(i, &credUser);
        if (FAILED(hr))
        {
            if (SUCCEEDED(firstFailure))
            {
                firstFailure = hr;
            }
            continue;
        }

        CSampleCredential *credential = new(std::nothrow) CSampleCredential();
        if (credential == nullptr)
        {
            credUser->Release();
            _ReleaseEnumeratedCredentials();
            return E_OUTOFMEMORY;
        }

        hr = credential->Initialize(
            _cpus,
            s_rgCredProvFieldDescriptors,
            s_rgFieldStatePairs,
            credUser);
        credUser->Release();

        if (SUCCEEDED(hr))
        {
            _credentials[_credentialCount++] = credential;
        }
        else
        {
            credential->Release();
            if (SUCCEEDED(firstFailure))
            {
                firstFailure = hr;
            }
        }
    }

    if (_credentialCount > 0)
    {
        return S_OK;
    }

    _ReleaseEnumeratedCredentials();
    return FAILED(firstFailure) ? firstFailure : S_OK;
}

HRESULT CSample_CreateInstance(_In_ REFIID riid, _Outptr_ void **ppv)
{
    if (ppv == nullptr)
    {
        return E_INVALIDARG;
    }

    *ppv = nullptr;
    CSampleProvider *provider = new(std::nothrow) CSampleProvider();
    if (provider == nullptr)
    {
        return E_OUTOFMEMORY;
    }

    const HRESULT hr = provider->QueryInterface(riid, ppv);
    provider->Release();
    return hr;
}
