<p align="center"><img src="resources/branding/logo.png" width="140" alt="BianLingo"></p>

# BianLingo

**World of Warcraft sohbetini anlık çevirin.** Gelen mesajları kendi dilinizde okuyun, yanıtlarınızı oyun üzerinde duran küçük bir pencerede çevirin.

[English](README.md) · **Türkçe** · [Diğer diller](README.md#bianlingo)

[Kaynak koddan derleme](docs/BUILDING.md) · [Gizlilik](PRIVACY.md) · [Türkçe desteğinin teknik kapsamı](docs/TURKISH_SUPPORT.md)

BianLingo ücretsiz, ticari olmayan bağımsız bir hayran projesidir. Blizzard Entertainment ile bağlantılı değildir; Blizzard tarafından onaylanmış veya desteklenmiş değildir.

## Neler yapar?

- Gelen sohbeti ve göndereceğiniz yanıtları ayrı hedef dillere çevirir.
- Bergamot, CTranslate2 veya Ollama ile bilgisayarınızda; kendi API bağlantınızla çevrimiçi çalışır.
- Sohbet sekmeleri, kanal filtreleri, engel listesi, değiştirilebilir görünümler ve isteğe bağlı OCR sunar.
- Eklentinin önbelleğindeki son mesajları `/bl replay` ile yeniden alır. Varsayılan önbellek 10 mesajdır; 1–100 arasında ayarlanabilir.
- Mesaja sol tıklayarak kanalına yanıt hazırlayabilir; sağ tıklayarak fısıltı, elle seviye sorgusu veya engelleme seçebilirsiniz.
- İsteğe bağlı UTF-8 günlükleri tutar. Günlükler varsayılan olarak kapalıdır.

## Türkçe kurulum

1. **Eklentiyi kurun.** Paketteki `AddOns/BianLingo` klasörünü oyun istemcinizin `Interface/AddOns/` klasörüne kopyalayın. Forever için son yol `World of Warcraft/_forever_/Interface/AddOns/BianLingo/BianLingo.toc` olmalıdır. Eklentiyi açıp `/reload` yazın.
2. **Masaüstü uygulamasını başlatın.** `BianLingo.exe` ve `data` klasörünü birlikte tutun. Sağ üstteki kedi düğmesi ayarları açar; düğmeyi sürüklemek pencereyi taşır.
3. **Arayüzü Türkçe yapın.** **Chat appearance → Interface language → Türkçe** seçip kaydedin. Türkçe Windows'ta varsayılan **Sistem dilini kullan** seçeneği de Türkçeyi açar. Arayüz dili ile sohbet hedefleri birbirinden bağımsızdır.
4. **Oyun eklentisini Türkçe yapın.** Oyunda `/bl language tr`, ardından `/reload` yazın. Eklenti tercihi kaydedilir; İngilizce veya Çince istemcide de kullanılabilir. `/bl language system` oyun diline geri döner; `en` ve `zh` de seçilebilir. Masaüstü dil seçimi eklenti tercihini değiştirmez.
5. **Sohbet hedefini Türkçe seçin.** **API ve kullanım** bölümünde sohbet çeviri hedefini **Türkçe** yapın. **Çeviri kapsamı** bölümünden gerekli kanalları seçip ayarları kaydedin.
6. **Yanıtı çevirin.** Çıkış kutusu kısayoluna basın (varsayılan ` / · tuşu). Türkçe metni yazın, çıkış hedefini **İngilizce** seçin ve Enter'a basın. Sonuç panoya kopyalanır; oyuna kendiniz yapıştırın. Türkçe klavye düzeninizde gerekirse ayarlardan başka bir kısayol atayın.
7. **Sohbet düzenini eşitleyin.** Oyun sohbet pencerelerini ayarladıktan sonra `/bl windows` yazın. Alıcı, tam düzen gelince mevcut sekmelerini otomatik değiştirip kaydeder.

Eklenti mesajları oyun API'sinden alıp görünür piksellerle aktarır; masaüstü uygulaması bunları çözer. Oyun belleği okunmaz, kod enjekte edilmez ve sohbet otomatik gönderilmez. Oyunu pencereli veya kenarlıksız pencereli çalıştırın.

## İngilizce ↔ Türkçe çevrimdışı çeviri

**Yerel CTranslate2** bağlantısını seçin. Sohbet hedefini Türkçe yaptıktan sonra **Geçerli dil paketini hazırla** veya **Dil paketlerini yönet…** ile `en-tr` ve `tr-en` yönlerini hazırlayın. İki yön toplam yaklaşık **629 MB** indirir; çalışma ortamı tam Windows paketinde bulunur. İndirme yalnızca sizin başlattığınız hazırlama sırasında yapılır; sohbet çevirisi sırasında ağdan model indirilmez.

| Yön | Model | Asıl model lisansı |
|---|---|---|
| İngilizce → Türkçe | Helsinki-NLP/opus-mt-tc-big-en-tr, CTranslate2 dönüşümü | CC-BY-4.0 |
| Türkçe → İngilizce | Helsinki-NLP/opus-mt-tr-en, CTranslate2 dönüşümü | Apache-2.0 |

Dosyalar sabit sürümler, boyut ve SHA-256 değerleriyle doğrulanır. Atıflar, kaynak bağlantıları ve lisans metinleri modellerle saklanır. Dönüşüm yayıncısının Apache-2.0 beyanı, İngilizce→Türkçe asıl modelinin CC-BY-4.0 koşullarını değiştirmez. Ayrıntılar: [CTranslate2](docs/CTRANSLATE2_TRANSLATION.md).

Gelen yerel sohbet yönlendirmesi İngilizce kaynak varsayar; rastgele kaynak dil tespiti yapmaz. Türkçe sohbet hedefi, elle İngilizceye yanıt verirken kaynak dil olarak kullanılır. Model kalitesi kusursuz değildir: oyun kısaltmalarını yanlış çevirebilir veya cümlenin bir bölümünü atlayabilir. Göndermeden önce çeviriyi kontrol edin. Bergamot kataloğunda Türkçe paketi yoktur; Türkçe arayüz seçmek Bergamot'a Türkçe model eklemez.

## OpenAI / GPT bağlantısı

**API ve kullanım** listesinden hazır **OpenAI** bağlantısını seçin, kendi [OpenAI API anahtarınızı](https://platform.openai.com/api-keys) uygulamadaki anahtar alanına girip kaydedin. **Test isteği gönder** seçeneği gerçek, ücretlendirilebilir kısa bir istek gönderir.

| Ayar | Başlangıç değeri |
|---|---|
| Temel URL | `https://api.openai.com/v1` |
| Model | `gpt-6.1-terra` (değiştirilebilir) |
| Biçim | OpenAI Responses |
| Kimlik doğrulama | Otomatik / Bearer |
| Tam URL | Kapalı |
| Ek parametreler | `{"store":false,"reasoning":{"effort":"none"}}` |
| Bakiye sorgusu | Kapalı |

Bu profil resmî OpenAI API'sini kullanır. **ChatGPT aboneliği ile API faturalandırması ayrıdır.** Abonelikle uygulamaya giriş yapılmaz; API anahtarı gerekir. Anahtarı sohbete veya kaynak koduna yazmayın, uygulamaya girin. İstek gönderilince metin OpenAI'ya iletilir. Diğer modeller için desteklenen adı ve gerekirse ek parametreleri değiştirebilirsiniz. Model erişimi, fiyatlar ve kotalar hesabınıza bağlıdır. [OpenAI model belgesi](https://developers.openai.com/api/docs/models/gpt-6.1-terra) · [Ayrı faturalandırma](https://help.openai.com/en/articles/9039756-managing-billing-for-chatgpt-and-the-api-platform).

Hazır OpenAI profili mevcut anahtarları veya etkin bağlantıyı değiştirmeden bir kez eklenir. Kaydedip silerseniz sonraki açılışta geri gelmez. API bağlantı sınırı doluysa otomatik eklenmez; bir yer açıp elle bağlantı ekleyebilirsiniz. DeepSeek, Gemini, Ollama ve özel sağlayıcılar da kullanılabilir. [Bağlantı kılavuzu](docs/PROVIDERS.md).

## Gereksinimler ve Forever

- Windows 10/11 x64. Pencere OCR'si için Windows 10 1903 veya sonrası gerekir. macOS sürümü geliştirme aşamasındadır.
- BianLingo masaüstü uygulaması ve uyumlu oyun eklentisi birlikte gerekir.
- Forever TOC arayüzü `16001` olarak tanımlıdır. Türkçe metin, tam Forever oyuncu adları, önbellek, yeniden gönderim ve korumalı sohbet davranışları Lua 5.1 simülasyonunda test edilir. Bu, canlı oyunda görüntü yakalama veya tüm istemci özelliklerinin doğrulandığı anlamına gelmez.
- `/bl version` ile sürümü gönderip masaüstü **Durum** sayfasından uyumluluğu kontrol edebilirsiniz.

## Gizlilik ve lisans

Ayarlar, şifreli API anahtarları, modeller ve önbellek uygulamanın yanındaki `UserData` klasöründe tutulur. Günlükler özel mesajlar ve oyuncu adları içerebilir. Yerel motorlar çeviriyi bilgisayarınızda yapar; çevrimiçi bağlantılar metni seçtiğiniz sağlayıcıya gönderir. [Gizlilik politikası](PRIVACY.md).

Proje kodu [MIT](LICENSE) lisanslıdır. Modeller ve bağımlılıklar kendi lisanslarını korur: [Üçüncü taraf bildirimleri](THIRD_PARTY_NOTICES.md). World of Warcraft ve Blizzard Entertainment ilgili hak sahiplerinin ticari markalarıdır.
