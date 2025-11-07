# C 言語プロセス間通信 - メッセージキューサンプル

このプロジェクトは、C 言語で System V メッセージキューを使用したプロセス間通信のサンプルコードです。

## 🐳 Dev Container 対応

このプロジェクトは**Dev Container**に対応しており、Windows 環境でも Linux の System V IPC を使用できます。

### Dev Container 環境での起動方法

1. **VS Code**で本フォルダを開く
2. **Ctrl+Shift+P** → "Dev Containers: Reopen in Container"を選択
3. Linux 環境が自動で構築され、すぐに開発開始！

## ファイル構成

- `message_queue.h` - ヘッダーファイル（構造体と関数プロトタイプ）
- `message_queue.c` - メッセージキュー操作の実装
- `sender.c` - メッセージ送信プロセス
- `receiver.c` - メッセージ受信プロセス
- `demo_producer.c` - 自動メッセージ送信デモ
- `demo_consumer.c` - メッセージ受信デモ
- `Makefile` - ビルド用 Makefile
- `.devcontainer/` - Dev Container 設定

## コンパイル方法

### Dev Container 環境

```bash
make
```

### ローカル Linux 環境

```bash
make
```

または個別にコンパイル：

```bash
gcc -o sender sender.c message_queue.c
gcc -o receiver receiver.c message_queue.c
```

## 実行方法

### 🎯 対話型デモ

#### 1. 受信プロセスを起動

```bash
./receiver
```

#### 2. 別のターミナルで送信プロセスを起動

```bash
./sender
```

### 🚀 自動デモ

#### 1. コンシューマーを起動

```bash
./demo_consumer
```

#### 2. 別のターミナルでプロデューサーを起動

```bash
./demo_producer
```

## 使用方法

1. `receiver`を起動すると、メッセージの受信待機状態になります
2. `sender`を起動し、メッセージを入力して送信します
3. `receiver`で送信されたメッセージが表示されます
4. 送信を終了するには`sender`で"quit"と入力
5. 受信を終了するには`receiver`で Ctrl+C を押すか、`sender`から"terminate"メッセージを送信

## 主な機能

- **メッセージキューの作成と管理**
- **メッセージの送受信**
- **適切なリソースクリーンアップ**
- **エラーハンドリング**
- **シグナルハンドリング**

## 注意事項

- **Dev Container 推奨**: Windows では Dev Container を使用して Linux 環境で実行
- **WSL 代替**: WSL（Windows Subsystem for Linux）でも実行可能
- **ネイティブ Windows**: System V IPC は使用不可（Windows 用実装が必要）
- メッセージキューは手動でクリーンアップされない場合、システムに残り続ける可能性があります
- `ipcs`コマンドでシステム内のメッセージキューを確認できます
- `ipcrm`コマンドで不要なメッセージキューを削除できます

## 🔧 開発環境情報

- **ベースイメージ**: Ubuntu 22.04
- **コンパイラ**: GCC with C99 standard
- **デバッグツール**: GDB, Valgrind, strace
- **VS Code 拡張**: C/C++ Extension Pack, Makefile Tools
