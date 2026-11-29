// Vendored from Cemu-nx (https://github.com/NaGaa95/Cemu-nx),
// commit 2979481dfd2e1933e453af8a6e8e6f1476538530.
// Original: switch_launcher/source/forwarder.h.
// Copyright (c) 2025 naga. Licensed under MPL-2.0; see THIRD_PARTY_NOTICES.md and
// licenses/Cemu-nx-MPL-2.0.txt.
// Modified for LunaNX: title ID, config directory, icon bytes and application NRO are
// supplied by the caller; the Cemu launcher and legacy-forwarder cleanup are removed.

#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

struct ForwarderRequest
{
    std::uint64_t title_id = 0;
    std::string title;
    std::string author;
    std::string config_directory;       // sdmc:/switch/LunaNX/forwarders
    std::string application_nro_path;   // sdmc:/switch/LunaNX/LunaNX.nro
    std::string arguments;              // --game "a-..." or empty for the launcher
    std::vector<std::uint8_t> icon_jpeg;
};

enum class ForwarderStage : int
{
    Validation = 0,
    CryptoService,
    ContentService,
    ApplicationService,
    HeaderKey,
    Configuration,
    Permissions,
    Build,
    Content,
    Metadata,
    ConfigurationCommit,
    ApplicationRecord,
};

struct ForwarderResult
{
    bool ok = false;
    ForwarderStage stage = ForwarderStage::Validation;
    std::uint32_t result = 0;
    std::string detail;
};

ForwarderResult forwarder_create(const ForwarderRequest& request);
