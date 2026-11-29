#pragma once

#include "Runner.h"

#include <QJsonObject>
#include <optional>

namespace CustomRunner {

QString githubRepo(const QString& url);
// Canonical local folder path, or empty when the input is not an existing directory.
QString localDir(const QString& input);
// Local-folder equivalent of matchesVictory(): the VIctory workspace files exist.
bool matchesVictoryLocal(const QString& dir, bool* needsTables);
// The folder's own GitHub remote ("owner/name"): what a local runner's card
// names instead of a fake URL. Empty when the folder is no GitHub checkout.
QString gitHubRepo(const QString& dir);
// Shown on a fresh local runner until the user writes their own.
QString defaultLocalSummary();
// Longest description a local runner keeps; the edit fields cap input at it too.
inline constexpr int kLocalSummaryMaxLength = 140;
bool matchesVictory(const QJsonObject& tree, bool* needsTables);
// The pre-cache command the fork defines in apps/victory/src/main.rs at the pinned commit: "warm"
// (warm <paths>), "translate" (translate --cache --pipelines <paths>), or empty when the source shows
// neither, so a fork that cannot pre-cache is never offered one it does not implement.
QString precacheContract(const QByteArray& mainRs);
// "play" when the CLI defines a Play command, else "run".
QString launchCommand(const QByteArray& mainRs);
std::optional<RunnerSpec> victory(const QString& repo, const QJsonObject& source);
// Local-folder runner: builds the checkout in place with the same steps, without cloning.
std::optional<RunnerSpec> victoryLocal(const QString& name, const QString& dir, const QJsonObject& source);
bool isWindowsExecutable(const QString& path);

}
