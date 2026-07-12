# エコーサーバー＆クライアント

## Overview

C言語でソケット通信(TCP)を書く練習です。   
クライアントから送信された文字列をそのままおうむ返しします。

## Usage

### Server

```
$ gcc -o echo_server ./echo_server.c
$ ./echo_server
```
デフォルトで8080ポートで待ち受けます。   
別のポートを指定する場合は、引数で指定します。   
```
$ ./echo_server 8081
```

### Client

```
$ gcc -o echo_client ./echo_client.c
$ ./echo_client
```

デフォルトでlocalhostの8080ポートに接続します。
ホストとポートは引数で指定することもできます。

```
$ ./echo_client --host 192.168.10.109 --port 8081
```

## Reference

- [ふつうのLinuxプログラミング](https://i.loveruby.net/ja/linuxprog/)
- [C言語で学ぶモダンなソケットAPI入門](https://qiita.com/tajima_taso/items/b8f2ee3eb84880778cad)