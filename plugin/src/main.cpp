// Fallout4_VN_GenderSwap - F4SE Plugin (CommonLibF4)
// Tu dong nhan dien gioi tinh PlayerCharacter (Nam = Nate / Nu = Nora)
// va doi xưng hô cho 7.309 dong thoai tu bang Fallout4_VN_GenderSwap.tsv.
//
// Lưu ý:
// - File .STRINGS/.ILSTRINGS mac dinh trong Data/Strings/ la ban NAM (Nate).
// - Khi load save nhan vat NU (Nora), plugin tra bang map va doi chuoi hien thi
//   (Nam -> Nu) truoc khi xuat ra Subtitle / Menu.
// - Khi load lai save NAM (Nate), plugin tat che do swap -> hien thi ban NAM goc.

#include "F4SE/F4SE.h"
#include "RE/Fallout.h"
#include "REX/W32.h"

#include <atomic>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>

namespace {
    std::unordered_map<std::string, std::string> g_namToNu;
    std::atomic<bool> g_isFemalePlayer{ false };

    std::string UnescapeTSV(const std::string& in) {
        std::string out;
        out.reserve(in.size());
        for (size_t i = 0; i < in.size(); ++i) {
            if (in[i] == '\\' && i + 1 < in.size()) {
                char n = in[i + 1];
                if (n == 'n') { out.push_back('\n'); ++i; continue; }
                if (n == 'r') { out.push_back('\r'); ++i; continue; }
                if (n == 't') { out.push_back('\t'); ++i; continue; }
                if (n == '\\') { out.push_back('\\'); ++i; continue; }
            }
            out.push_back(in[i]);
        }
        return out;
    }

    bool LoadGenderTable(const char* path) {
        std::ifstream f(path);
        if (!f.is_open()) {
            logger::error("Khong mo duoc file bang xưng hô: {}", path);
            return false;
        }
        std::string line;
        std::getline(f, line); // skip header
        size_t loaded = 0;
        while (std::getline(f, line)) {
            if (line.empty()) continue;
            std::vector<std::string> cols;
            std::stringstream ss(line);
            std::string cell;
            while (std::getline(ss, cell, '\t')) {
                cols.push_back(cell);
            }
            if (cols.size() >= 5) {
                std::string nam = UnescapeTSV(cols[3]);
                std::string nu  = UnescapeTSV(cols[4]);
                if (!nam.empty() && nam != nu && g_namToNu.find(nam) == g_namToNu.end()) {
                    g_namToNu.emplace(std::move(nam), std::move(nu));
                    ++loaded;
                }
            }
        }
        logger::info("Da nap {} cap xưng hô Nam -> Nu.", loaded);
        return loaded > 0;
    }

    void RefreshPlayerGender() {
        auto* player = RE::PlayerCharacter::GetSingleton();
        if (!player) {
            g_isFemalePlayer.store(false);
            return;
        }
        auto* base = player->GetActorBase();
        if (!base) {
            g_isFemalePlayer.store(false);
            return;
        }
        bool isFemale = (base->GetSex() == RE::SEX::kFemale);
        g_isFemalePlayer.store(isFemale);
        logger::info("Gioi tinh nhan vat hien tai: {}", isFemale ? "NU (Nora)" : "NAM (Nate)");
    }

    // Goi ham nay ben trong hook hien thi Subtitle / DialogueMenu (Scaleform / BSText)
    const char* SwapIfNeeded(const char* utf8Text) {
        if (!utf8Text || !g_isFemalePlayer.load()) {
            return utf8Text;
        }
        auto it = g_namToNu.find(utf8Text);
        if (it != g_namToNu.end()) {
            return it->second.c_str();
        }
        return utf8Text;
    }

    void OnF4SEMessage(F4SE::MessagingInterface::Message* msg) {
        if (!msg) return;
        switch (msg->type) {
        case F4SE::MessagingInterface::kGameDataReady:
            LoadGenderTable("Data/F4SE/Plugins/Fallout4_VN_GenderSwap.tsv");
            break;
        case F4SE::MessagingInterface::kNewGame:
        case F4SE::MessagingInterface::kPostLoadGame:
            RefreshPlayerGender();
            break;
        default:
            break;
        }
    }
}

extern "C" DLLEXPORT bool F4SEAPI F4SEPlugin_Query(const F4SE::QueryInterface*, F4SE::PluginInfo* info) {
    info->infoVersion = F4SE::PluginInfo::kVersion;
    info->name = "Fallout4_VN_GenderSwap";
    info->version = 100;
    return true;
}

extern "C" DLLEXPORT bool F4SEAPI F4SEPlugin_Load(const F4SE::LoadInterface* f4se) {
    F4SE::Init(f4se);
    if (auto* messaging = F4SE::GetMessagingInterface()) {
        messaging->RegisterListener(OnF4SEMessage);
    }
    logger::info("Fallout4_VN_GenderSwap v1.0.0 da nap.");
    // TODO (khi compile tren Windows voi CommonLibF4 dung phien ban game):
    //   1. Hook REL::ID cua SubtitleManager::QueueSubtitle / DialogueMenu::SetText
    //   2. Truyen chuoi text qua SwapIfNeeded(text) truoc khi day vao Scaleform.
    return true;
}
