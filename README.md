# dstmp

DSでインターネットが見れるかのテスト用。

- WFC設定でWi-Fi接続（先にWFC対応ソフトで接続先を設定しておく。WEP/オープンAPのみ、WPA不可）
- 自分のIP表示
- example.com をDNS解決してHTTP/1.0 GET、受信内容の先頭と総バイト数を表示
- Aボタンで再取得、STARTで終了
- HTTPSは不可（平文HTTPのみ）

ビルド: devkitPro (libnds + dswifi) で `make`
