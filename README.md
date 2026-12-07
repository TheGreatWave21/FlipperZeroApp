# Flipper Zero App

A minimal starter application for the Flipper Zero, built to be published to the official [Flipper Apps Catalog](https://github.com/flipperdevices/flipper-application-catalog) so it can be installed from the Flipper mobile app (iOS/Android) or Flipper Lab.

The app currently shows a small menu with one item, **Say hello**, which opens a hello screen. Press Back to return to the menu. It is intentionally tiny so you can extend it with your own scenes and features.

## Repository layout

| Path | Purpose |
| --- | --- |
| `application.fam` | uFBT/FBT app manifest: app ID, name, category, version, icon, author |
| `flipper_zero_app.c` | App lifecycle, view dispatcher, scene manager setup |
| `flipper_zero_app.h` | Shared types, enums and scene handler declarations |
| `scenes.c` | Menu scene and hello scene handlers |
| `icon.png` | 10x10 1-bit app icon required by the catalog |
| `docs/changelog.md` | Changelog referenced by the catalog manifest |
| `screenshots/` | Place real qFlipper screenshots here before publishing |
| `catalog/manifest.yml` | Ready-to-use Apps Catalog manifest (copy it into the catalog repo) |
| `.github/workflows/build.yml` | Builds the `.fap` and lints sources with the official uFBT GitHub Action |

## Build locally

Install [uFBT](https://github.com/flipperdevices/flipperzero-ufbt):

```powershell
py -m pip install --upgrade ufbt
```

From this directory:

```powershell
ufbt          # builds dist/flipper_zero_app.fap
ufbt launch   # uploads and starts it on a Flipper connected over USB
```

Every push also runs the same build in GitHub Actions; the resulting `.fap` is attached to the workflow run as an artifact.

## Publish to the Apps Catalog

The catalog does **not** host source code or `.fap` files. It hosts `manifest.yml` files that point at a public GitHub repository. The app is built automatically by Flipper's infrastructure after your manifest is merged.

Before submitting:

1. Keep this repository **public** and licensed under an open-source license (MIT here).
2. Add at least one real screenshot taken with the **qFlipper screenshot feature** to `screenshots/` (see `screenshots/README.md`). Do not resize or convert it.
3. Increment `fap_version` in `application.fam` for every release. The version must be in `major.minor` format and greater than the previously published version.
4. Commit and push everything. Then copy the commit SHA of the commit that contains the app source. `catalog/manifest.yml` in this repo already contains the SHA of the first release commit — update it if you publish source from a later commit.

Then submit the manifest:

1. Fork [flipperdevices/flipper-application-catalog](https://github.com/flipperdevices/flipper-application-catalog) and clone your fork.
2. Create a branch named `TheGreatWave21/flipper_zero_app_1.0`.
3. Copy `catalog/manifest.yml` from this repo to `applications/Tools/flipper_zero_app/manifest.yml` in your fork (optionally add an extra `README.md` there).
4. Open a pull request using the repository's PR template.
5. After moderation (usually 1–2 business days), the app appears in the **Apps** section of the official mobile app and in Flipper Lab. Users can then install it via **Hub → Apps → Install** on the phone.

To publish an update later: bump `fap_version`, commit, push, update the `commit_sha` in your catalog manifest, and open a new PR.

## License

MIT — see [LICENSE](LICENSE).
