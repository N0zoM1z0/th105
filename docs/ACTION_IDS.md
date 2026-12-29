# Character action ids

Fighter action numbers follow the card tables the game loads:

- **Skills** are `500 + 20 * slot + 5 * variant` plus 0 (B), 1 (C), 2 (air B) or
  3 (air C). The slot is the command (236, 214, ...) in the character's input
  policy, and skill card `100 + 4 * variant + slot` selects the variant.
  Patchouli has five slots, so her card is `100 + 5 * variant + slot`.
- **Spell cards** `200 + n` run action `600 + n`, or `650 + n` in the air.
- **Story records** are `4 * spell + difficulty`; records 248-255 run no pattern.
  The story controller picks the 710-771 actions per spell.

Object actions (800 and up) take the name of the move whose action spawns them
(`<Name>Object...`), with `Child` for an object spawned by another object and a
letter when one move owns several. `Unlisted` marks an object of a skill or
spell slot that no card teaches. Every object set shares 980, 998 and 999
(`FighterCommonObjectAction`). A few ids keep their number because the game
never creates those objects: no spawn call names them outside their own code, so
no move owns them. Marisa 809, Patchouli 822, 823 and 861, Remilia 803 and
Tenshi 899 also have no pattern in the character data (`<name>.pat` across
`th105a.dat`, `th105b.dat` and `th105c.dat`). Aya 803, Marisa 856, 902, 910,
912, 913 and 989, Reimu 804 and Sakuya 804 still have patterns, left over in the
data. `CastEffect` marks an object with no spawn call that retires when its
owner leaves one spell action.

A skill action that no card reaches is `<Name>SkillSlotNFormM`, and a spell with
no row in the card table is `<Name>SpellUnlisted2NN`. `SkillFollowUp` (+4) is the
fifth action of a skill's block, which the skill itself enters.

Fighter actions with no card are named by what selects them:
`<Name>FollowUpAction` and `<Name>StoryStageAction` in the same headers, and
the shared reaction, held and crush enumerations in
`src/characters/FighterCommandBits.hpp`.

The tables give the Japanese name behind each enumerator in
`src/characters/<name>/<Name>Actions.hpp`. They come from
`data/csv/<name>/spellcard.csv` and `storyspell.csv` in `th105a.dat`.

## Reimu

| Card or record | Enumerator stem | Game name |
| --- | --- | --- |
| card 100 | `ReimuSkillHakureiAmulet` | 博麗アミュレット |
| card 101 | `ReimuSkillKeiseijin` | 警醒陣 |
| card 102 | `ReimuSkillAkuuketsu` | 亜空穴 |
| card 103 | `ReimuSkillShoutenkyaku` | 昇天脚 |
| card 104 | `ReimuSkillYoukaiBuster` | 妖怪バスター |
| card 105 | `ReimuSkillKeibakujin` | 繋縛陣 |
| card 106 | `ReimuSkillFuumaAkuuketsu` | 封魔亜空穴 |
| card 107 | `ReimuSkillShouchiShoutenkyaku` | 抄地昇天脚 |
| card 108 | `ReimuSkillSpreadAmulet` | 拡散アミュレット |
| card 109 | `ReimuSkillJoochijin` | 常置陣 |
| card 110 | `ReimuSkillSetsunaAkuuketsu` | 刹那亜空穴 |
| card 200 | `ReimuSpellMusouMyouju` | 霊符「夢想妙珠」 |
| card 201 | `ReimuSpellMusouFuuin` | 神霊「夢想封印」 |
| card 206 | `ReimuSpellHappouKibakujin` | 神技「八方鬼縛陣」 |
| card 208 | `ReimuSpellMeijuAntou` | 珠符「明珠暗投」 |
| card 209 | `ReimuSpellOnmyouHougyoku` | 宝符「陰陽宝玉」 |
| card 210 | `ReimuSpellOnmyouKishinGyoku` | 宝具「陰陽鬼神玉」 |
| card 214 | `ReimuSpellTenhaFuujinkyaku` | 神技「天覇風神脚」 |
| card 219 | `ReimuSpellMusouTensei` | 「夢想天生」 |
| story 0 | `ReimuStoryYakuyokeKigan` | 祈願「厄除け祈願」 |
| story 4 | `ReimuStoryOdoruOnmyouDama` | 宝符「躍る陰陽玉」 |
| story 8 | `ReimuStoryNijuuDaiKekkai` | 夢境「二重大結界」 |
| story 12 | `ReimuStoryShinreiHouju` | 光霊「神霊宝珠」 |
| story 16 | `ReimuStoryKyoukaiMiko` | 「境界の内側に潜む霊と不思議な巫女」 |

## Marisa

| Card or record | Enumerator stem | Game name |
| --- | --- | --- |
| card 100 | `MarisaSkillWitchLeyLine` | ウィッチレイライン |
| card 101 | `MarisaSkillMiasmaSweep` | ミアズマスウィープ |
| card 102 | `MarisaSkillGroundStardust` | グラウンドスターダスト |
| card 103 | `MarisaSkillMeteonicDebris` | メテオニックデブリ |
| card 104 | `MarisaSkillRadialStrike` | ラジアルストライク |
| card 105 | `MarisaSkillBaskySweeper` | バスキースウィーパー |
| card 106 | `MarisaSkillDevildomTorch` | デビルダムトーチ |
| card 107 | `MarisaSkillNarrowSpark` | ナロースパーク |
| card 108 | `MarisaSkillUpSweep` | アップスウィープ |
| card 109 | `MarisaSkillStellarMissile` | ステラミサイル |
| card 111 | `MarisaSkillGreenSpread` | グリーンスプレッド |
| card 200 | `MarisaSpellMasterSpark` | 恋符「マスタースパーク」 |
| card 202 | `MarisaSpellFinalSpark` | 魔砲「ファイナルスパーク」 |
| card 203 | `MarisaSpellDragonMeteor` | 星符「ドラゴンメテオ」 |
| card 205 | `MarisaSpellStardustReverie` | 魔符「スターダストレヴァリエ」 |
| card 206 | `MarisaSpellEscapeVelocity` | 星符「エスケープベロシティ」 |
| card 207 | `MarisaSpellBlazingStar` | 彗星「ブレイジングスター」 |
| card 208 | `MarisaSpellMeteonicShower` | 星符「メテオニックシャワー」 |
| card 211 | `MarisaSpellLuminousStrike` | 光符「ルミネスストライク」 |
| card 215 | `MarisaSpellOrrerysSun` | 儀符「オーレリーズサン」 |
| card 219 | `MarisaSpellFruitfulMasterSpark` | 邪恋「実りやすいマスタースパーク」 |
| story 0 | `MarisaStoryPolarisUnique` | 星符「ポラリスユニーク」 |
| story 4 | `MarisaStoryOrrerysUniverse` | 天儀「オーレリーズユニバース」 |
| story 8 | `MarisaStoryFruitfulMasterSpark` | 邪恋「実りやすいマスタースパーク」 |

## Sakuya

| Card or record | Enumerator stem | Game name |
| --- | --- | --- |
| card 100 | `SakuyaSkillCloseUpMagic` | クロースアップマジック |
| card 101 | `SakuyaSkillBounceNoBounce` | バウンスノーバウンス |
| card 102 | `SakuyaSkillMagicStarSword` | マジックスターソード |
| card 103 | `SakuyaSkillVanishingEverything` | バニシングエブリシング |
| card 104 | `SakuyaSkillPropellingSilver` | プロペリングシルバー |
| card 105 | `SakuyaSkillSquareRicochet` | スクウェアリコシェ |
| card 106 | `SakuyaSkillRikenNoKen` | 離剣の見 |
| card 107 | `SakuyaSkillPerfectMaid` | パーフェクトメイド |
| card 200 | `SakuyaSpellKillingDoll` | 幻符「殺人ドール」 |
| card 201 | `SakuyaSpellPrivateSquare` | 時符「プライベートスクウェア」 |
| card 202 | `SakuyaSpellInscribeRedSoul` | 傷符「インスクライブレッドソウル」 |
| card 203 | `SakuyaSpellNightMistMurderer` | 幻葬「夜霧の幻影殺人鬼」 |
| card 204 | `SakuyaSpellSakuyasWorld` | 「咲夜の世界」 |
| card 205 | `SakuyaSpellSoulSculpture` | 傷魂「ソウルスカルプチュア」 |
| card 206 | `SakuyaSpellSilverBound` | 銀符「シルバーバウンド」 |
| card 207 | `SakuyaSpellEternalMeek` | 奇術「エターナルミーク」 |
| card 208 | `SakuyaSpellLuminesRicochet` | 速符「ルミネスリコシェ」 |
| card 209 | `SakuyaSpellStopwatch` | 時符「咲夜特製ストップウォッチ」 |
| story 0 | `SakuyaStorySilverBound` | 銀符「シルバーバウンド」 |
| story 4 | `SakuyaStoryStopwatch` | 時符「咲夜特製ストップウォッチ」 |
| story 8 | `SakuyaStoryMyKnifeRecursion` | 幻術「マイナイフリカージョン」 |
| story 12 | `SakuyaStorySilverAcute360` | 時符「シルバーアキュート３６０」 |

## Alice

| Card or record | Enumerator stem | Game name |
| --- | --- | --- |
| card 100 | `AliceSkillNingyouSousou` | 人形操創 |
| card 101 | `AliceSkillNingyouMusou` | 人形無操 |
| card 102 | `AliceSkillNingyouOkisou` | 人形置操 |
| card 103 | `AliceSkillNingyouShinki` | 人形振起 |
| card 104 | `AliceSkillNingyouKisou` | 人形帰巣 |
| card 105 | `AliceSkillNingyouKasou` | 人形火葬 |
| card 106 | `AliceSkillNingyouSensou` | 人形千槍 |
| card 107 | `AliceSkillNingyouSp` | 人形ＳＰ |
| card 109 | `AliceSkillOoedoKarakuriDoll` | 大江戸爆薬からくり人形 |
| card 111 | `AliceSkillSeekerWire` | シーカーワイヤー |
| card 200 | `AliceSpellArtfulSacrifice` | 魔符「アーティフルサクリファイス」 |
| card 201 | `AliceSpellLittleLegion` | 戦符「リトルレギオン」 |
| card 202 | `AliceSpellShanghaiDoll` | 咒符「上海人形」 |
| card 203 | `AliceSpellReturnInanimateness` | 魔操「リターンイナニメトネス」 |
| card 204 | `AliceSpellDollsWar` | 戦操「ドールズウォー」 |
| card 205 | `AliceSpellHouraiDoll` | 咒詛「蓬莱人形」 |
| card 206 | `AliceSpellSeekerDolls` | 偵符「シーカードールズ」 |
| card 207 | `AliceSpellHollandDoll` | 紅符「和蘭人形」 |
| card 208 | `AliceSpellFutureBunraku` | 人形「未来文楽」 |
| card 209 | `AliceSpellTripWire` | 注力「トリップワイヤー」 |
| story 0 | `AliceStorySuicideSquad` | 足軽「スーサイドスクワッド」 |
| story 4 | `AliceStorySoldierOfCross` | 剣符「ソルジャーオブクロス」 |
| story 8 | `AliceStorySoullessFolkDance` | 人形「魂のないフォークダンス」 |

## Patchouli

| Card or record | Enumerator stem | Game name |
| --- | --- | --- |
| card 100 | `PatchouliSkillSummerRed` | サマーレッド |
| card 101 | `PatchouliSkillWinterElement` | ウィンターエレメント |
| card 102 | `PatchouliSkillSpringWind` | スプリングウィンド |
| card 103 | `PatchouliSkillAutumnEdge` | オータムエッジ |
| card 104 | `PatchouliSkillDoyouSpear` | ドヨースピア |
| card 105 | `PatchouliSkillSummerFlame` | サマーフレイム |
| card 106 | `PatchouliSkillCondensedBubble` | コンデンスドバブル |
| card 107 | `PatchouliSkillFlashOfSpring` | フラッシュオブスプリング |
| card 108 | `PatchouliSkillAutumnBlade` | オータムブレード |
| card 109 | `PatchouliSkillEmeraldCity` | エメラルドシティ |
| card 200 | `PatchouliSpellStElmoPillar` | 火金符「セントエルモピラー」 |
| card 201 | `PatchouliSpellNoachianDeluge` | 土水符「ノエキアンデリュージュ」 |
| card 202 | `PatchouliSpellElementalHarvester` | 金木符「エレメンタルハーベスター」 |
| card 203 | `PatchouliSpellRoyalFlare` | 日符「ロイヤルフレア」 |
| card 204 | `PatchouliSpellSilentSelene` | 月符「サイレントセレナ」 |
| card 205 | `PatchouliSpellPhilosophersStone` | 火水木金土符「賢者の石」 |
| card 206 | `PatchouliSpellJellyfishPrincess` | 水符「ジェリーフィッシュプリンセス」 |
| card 207 | `PatchouliSpellSatelliteHimawari` | 月木符「サテライトヒマワリ」 |
| card 210 | `PatchouliSpellPhotosynthesis` | 日木符「フォトシンセシス」 |
| story 0 | `PatchouliStoryAkibaSummer` | 火符「アキバサマー」 |
| story 4 | `PatchouliStoryJellyfishPrincess` | 水符「ジェリーフィッシュプリンセス」 |
| story 8 | `PatchouliStorySunshineReflector` | 月金符「サンシャインリフレクター」 |

## Youmu

| Card or record | Enumerator stem | Game name |
| --- | --- | --- |
| card 100 | `YoumuSkillHanshaGekaiZan` | 反射下界斬 |
| card 101 | `YoumuSkillGengetsuZan` | 弦月斬 |
| card 102 | `YoumuSkillShoujiRutenZan` | 生死流転斬 |
| card 103 | `YoumuSkillYorimashiNoBaku` | 憑坐の縛 |
| card 104 | `YoumuSkillKekkaFuzaZan` | 結跏趺斬 |
| card 105 | `YoumuSkillFushiOriMuken` | 伏折無間 |
| card 106 | `YoumuSkillShinshouZan` | 心抄斬 |
| card 107 | `YoumuSkillAshikiTama` | 悪し魂 |
| card 109 | `YoumuSkillKeiganKen` | 炯眼剣 |
| card 111 | `YoumuSkillKushibiHanshin` | 奇び半身 |
| card 200 | `YoumuSpellGenseiZan` | 人符「現世斬」 |
| card 201 | `YoumuSpellMeisouZan` | 断命剣「冥想斬」 |
| card 202 | `YoumuSpellYuumeiNoKurin` | 魂符「幽明の苦輪」 |
| card 203 | `YoumuSpellMiraiEigouZan` | 人鬼「未来永劫斬」 |
| card 204 | `YoumuSpellMeishinJikouZan` | 断迷剣「迷津慈航斬」 |
| card 205 | `YoumuSpellYuumeiGumonji` | 魂魄「幽明求聞持聡明の法」 |
| card 206 | `YoumuSpellOukaSenSen` | 剣伎「桜花閃々」 |
| card 207 | `YoumuSpellJoubutsuTokudatsuZan` | 断霊剣「成仏得脱斬」 |
| story 0 | `YoumuStoryTennyoGaeshi` | 人智剣「天女返し」 |
| story 4 | `YoumuStorySenSenSanka` | 桜花剣「閃々散華」 |
| story 8 | `YoumuStorySoumokuJoubutsuZan` | 断想剣「草木成仏斬」 |
| story 12 | `YoumuStoryRoukanMindsEye` | 瞑斬「楼観から弾をも断つ心の眼」 |

## Remilia

| Card or record | Enumerator stem | Game name |
| --- | --- | --- |
| card 100 | `RemiliaSkillDemonLordWalk` | デーモンロードウォーク |
| card 101 | `RemiliaSkillServantFlier` | サーヴァントフライヤー |
| card 102 | `RemiliaSkillDemonLordCradle` | デーモンロードクレイドル |
| card 103 | `RemiliaSkillDemonLordArrow` | デーモンロードアロー |
| card 104 | `RemiliaSkillVampireClaw` | ヴァンパイアクロウ |
| card 105 | `RemiliaSkillChainGang` | チェーンギャング |
| card 106 | `RemiliaSkillRocketKickUp` | ロケットキックアップ |
| card 107 | `RemiliaSkillSealingFear` | シーリングフィア |
| card 109 | `RemiliaSkillDemonsDinnerFork` | デモンズディナーフォーク |
| card 200 | `RemiliaSpellRedNightlessCastle` | 紅符「不夜城レッド」 |
| card 201 | `RemiliaSpellHeartBreak` | 必殺「ハートブレイク」 |
| card 202 | `RemiliaSpellDemonKingCradle` | 夜符「デーモンキングクレイドル」 |
| card 203 | `RemiliaSpellScarletDevil` | 紅魔「スカーレットデビル」 |
| card 204 | `RemiliaSpellSpearTheGungnir` | 神槍「スピア・ザ・グングニル」 |
| card 205 | `RemiliaSpellDraculaCradle` | 夜王「ドラキュラクレイドル」 |
| card 206 | `RemiliaSpellBadLadyScramble` | 夜符「バッドレディスクランブル」 |
| card 207 | `RemiliaSpellMiserableFate` | 運命「ミゼラブルフェイト」 |
| story 0 | `RemiliaStoryMiserableFate` | 運命「ミゼラブルフェイト」 |
| story 4 | `RemiliaStoryBombardNight` | 夜符「ボンバードナイト」 |
| story 8 | `RemiliaStoryVampireSwoop` | 蝙蝠「ヴァンパイアスウープ」 |
| story 12 | `RemiliaStoryRemiliaStalker` | 神鬼「レミリアストーカー」 |

## Yuyuko

| Card or record | Enumerator stem | Game name |
| --- | --- | --- |
| card 100 | `YuyukoSkillYuukochou` | 幽胡蝶 |
| card 101 | `YuyukoSkillMishouNoHikari` | 未生の光 |
| card 102 | `YuyukoSkillShikkaiHoukou` | 悉皆彷徨 |
| card 103 | `YuyukoSkillKochouYumeNoMai` | 胡蝶夢の舞 |
| card 104 | `YuyukoSkillKoushiNoRei` | 好死の霊 |
| card 105 | `YuyukoSkillAgehaYari` | 鳳蝶紋の槍 |
| card 106 | `YuyukoSkillYuureiNoKanmitsu` | 誘霊の甘蜜 |
| card 107 | `YuyukoSkillSakasaByoubu` | 逆さ屏風 |
| card 108 | `YuyukoSkillSphereBloom` | スフィアブルーム |
| card 200 | `YuyukoSpellGhastlyDream` | 死符「ギャストリドリーム」 |
| card 201 | `YuyukoSpellYomotsuHirasaka` | 冥符「黄泉平坂行路」 |
| card 202 | `YuyukoSpellMujuNoYume` | 霊符「无寿の夢」 |
| card 203 | `YuyukoSpellKashoNoEimin` | 死蝶「華胥の永眠」 |
| card 204 | `YuyukoSpellGensoukyouYomigaeri` | 再迷「幻想郷の黄泉還り」 |
| card 205 | `YuyukoSpellMujuPromissoryNote` | 寿命「无寿国への約束手形」 |
| card 206 | `YuyukoSpellChouNoHane` | 霊蝶「蝶の羽風生に暫く」 |
| card 207 | `YuyukoSpellAgehaShisou` | 蝶符「鳳蝶紋の死槍」 |
| card 208 | `YuyukoSpellYuugaYuugatou` | 幽雅「死出の誘蛾灯」 |
| story 0 | `YuyukoStoryMeikaiMysterySpot` | 幽符「冥界ミステリースポット」 |
| story 4 | `YuyukoStoryChouNoHane` | 霊蝶「蝶の羽風生に暫く」 |
| story 8 | `YuyukoStoryShishiteDaidanen` | 宴会「死して全て大団円」 |

## Yukari

| Card or record | Enumerator stem | Game name |
| --- | --- | --- |
| card 100 | `YukariSkillTamatebako` | 開けて悔しき玉手箱 |
| card 101 | `YukariSkillZenjiYouchou` | 禅寺に潜む妖蝶 |
| card 102 | `YukariSkillChinsekiSouryuu` | 枕石漱流 |
| card 103 | `YukariSkillGensouKyousouAna` | 幻想狂想穴 |
| card 104 | `YukariSkillItarutokoroSeizan` | 至る処に青山あり |
| card 105 | `YukariSkillGensouManjiGasa` | 幻想卍傘 |
| card 106 | `YukariSkillMatterAntimatterUniverse` | 物質と反物質の宇宙 |
| card 107 | `YukariSkillNikutaiBunkaiKi` | 肉体分解機 |
| card 108 | `YukariSkillMiwakuNoEsa` | 魅惑のエサ |
| card 200 | `YukariSpellShijuuKekkai` | 境符「四重結界」 |
| card 201 | `YukariSpellRanYakumo` | 式神「八雲藍」 |
| card 202 | `YukariSpellDimensionBoundary` | 境符「二次元と三次元の境界」 |
| card 203 | `YukariSpellCharmingShijuuKekkai` | 結界「魅力的な四重結界」 |
| card 204 | `YukariSpellChen` | 式神「橙」 |
| card 205 | `YukariSpellKyakkanKekkai` | 結界「客観結界」 |
| card 206 | `YukariSpellHikouchuuNest` | 幻巣「飛光虫ネスト」 |
| card 207 | `YukariSpellAddictiveBait` | 空餌「中毒性のあるエサ」 |
| card 215 | `YukariSpellAbandonedStation` | 廃線「ぶらり廃駅下車の旅」 |
| story 0 | `YukariStoryDopplerEffect` | 光弾「ドップラーエフェクト」 |
| story 4 | `YukariStorySplitEverything` | 捌器「全てを二つに別ける物」 |
| story 8 | `YukariStoryHikouchuuNest` | 幻巣「飛光虫ネスト」 |
| story 12 | `YukariStoryFrenziedFlyer` | 空餌「狂躁高速飛行体」 |
| story 16 | `YukariStoryYakumoNest` | 「八雲の巣」 |

## Suika

| Card or record | Enumerator stem | Game name |
| --- | --- | --- |
| card 100 | `SuikaSkillYoukiMitsu` | 妖気-密- |
| card 101 | `SuikaSkillJireiMitsu` | 地霊-密- |
| card 102 | `SuikaSkillYoukiSo` | 妖気-疎- |
| card 103 | `SuikaSkillSuiki` | 萃鬼 |
| card 104 | `SuikaSkillGanKiDama` | 元鬼玉 |
| card 105 | `SuikaSkillJireiSo` | 地霊-疎- |
| card 106 | `SuikaSkillEnmu` | 厭霧 |
| card 107 | `SuikaSkillSoki` | 疎鬼 |
| card 109 | `SuikaSkillHiOni` | 火鬼 |
| card 200 | `SuikaSpellTogakushiyamaNage` | 萃符「戸隠山投げ」 |
| card 201 | `SuikaSpellKibakuNoJutsu` | 酔神「鬼縛りの術」 |
| card 202 | `SuikaSpellMissingPower` | 鬼符「ミッシングパワー」 |
| card 203 | `SuikaSpellTajikaraNage` | 萃鬼「天手力男投げ」 |
| card 204 | `SuikaSpellSegakiShibari` | 酔夢「施餓鬼縛りの術」 |
| card 205 | `SuikaSpellMissingPurplePower` | 鬼神「ミッシングパープルパワー」 |
| card 206 | `SuikaSpellUnshuuMusan` | 霧符「雲集霧散」 |
| card 207 | `SuikaSpellRinkaJutsu` | 鬼火「超高密度燐禍術」 |
| card 208 | `SuikaSpellOoeyamaMinagoroshi` | 鬼符「大江山悉皆殺し」 |
| story 0 | `SuikaStoryOniDeepBreath` | 吐息「小鬼の深呼吸」 |
| story 4 | `SuikaStoryActiveJirei` | 火弾「地霊活性弾」 |
| story 8 | `SuikaStoryMissingPurplePower` | 鬼神「ミッシングパープルパワー」 |
| story 12 | `SuikaStoryMouMouMeiMu` | 鬼気「濛々迷霧」 |
| story 16 | `SuikaStoryMillionOni` | 「百万同一鬼」 |

## Udonge

| Card or record | Enumerator stem | Game name |
| --- | --- | --- |
| card 100 | `UdongeSkillMindExplosion` | マインドエクスプロージョン |
| card 101 | `UdongeSkillIllusionaryBlast` | イリュージョナリィブラスト |
| card 102 | `UdongeSkillFieldUltraRed` | フィールドウルトラレッド |
| card 103 | `UdongeSkillDisbeliefAspect` | ディスビリーフアスペクト |
| card 104 | `UdongeSkillMindBending` | マインドベンディング |
| card 105 | `UdongeSkillEyesightCleaning` | アイサイトクリーニング |
| card 106 | `UdongeSkillFieldUltraViolet` | フィールドウルトラバイオレット |
| card 107 | `UdongeSkillDisorderEye` | ディスオーダーアイ |
| card 108 | `UdongeSkillMindDropping` | マインドドロッピング |
| card 109 | `UdongeSkillRippleVision` | リップルヴィジョン |
| card 110 | `UdongeSkillUnderSenseBreak` | アンダーセンスブレイク |
| card 200 | `UdongeSpellCorollaVision` | 惑視「離円花冠(カローラヴィジョン)」 |
| card 202 | `UdongeSpellMindStarmine` | 幻爆「近眼花火(マインドスターマイン)」 |
| card 203 | `UdongeSpellCrownVision` | 幻惑「花冠視線(クラウンヴィジョン)」 |
| card 205 | `UdongeSpellLunaticRedEyes` | 「幻朧月睨(ルナティックレッドアイズ)」 |
| card 206 | `UdongeSpellDemotivation` | 弱心「喪心喪意(ディモチヴェイション)」 |
| card 207 | `UdongeSpellDiscarder` | 喪心「喪心創痍(ディスカーダー)」 |
| card 208 | `UdongeSpellGasWeaveBall` | 毒煙幕「瓦斯織物の玉」 |
| card 209 | `UdongeSpellKokushiMusouPill` | 生薬「国士無双の薬」 |
| story 0 | `UdongeStoryObsessioner` | 迫符「脅迫幻覚(オブセッショナー)」 |
| story 4 | `UdongeStoryBluffBarrage` | 幻弾「幻想視差(ブラフバラージ)」 |
| story 8 | `UdongeStoryParallelCross` | 幻兎「平行交差(パラレルクロス)」 |

## Aya

| Card or record | Enumerator stem | Game name |
| --- | --- | --- |
| card 100 | `AyaSkillShippuusen` | 疾風扇 |
| card 101 | `AyaSkillShissoufuubi` | 疾走風靡 |
| card 102 | `AyaSkillTenguTachiTsumuji` | 天狗の立風露 |
| card 103 | `AyaSkillAnyaNoTsubute` | 暗夜の礫 |
| card 104 | `AyaSkillReppuusen` | 烈風扇 |
| card 105 | `AyaSkillShissouYuubi` | 疾走優美 |
| card 106 | `AyaSkillTenguDownburst` | 天狗のダウンバースト |
| card 107 | `AyaSkillKamaitachiVeiling` | 鎌風ベーリング |
| card 109 | `AyaSkillTenguNameshi` | 天狗ナメシ |
| card 110 | `AyaSkillTenguDrum` | 天狗の太鼓 |
| card 200 | `AyaSpellMomijiSenpuu` | 旋符「紅葉扇風」 |
| card 201 | `AyaSpellTensonKourin` | 竜巻「天孫降臨の道しるべ」 |
| card 202 | `AyaSpellNingenKinsei` | 逆風「人間禁制の道」 |
| card 203 | `AyaSpellTenguMacroburst` | 突符「天狗のマクロバースト」 |
| card 205 | `AyaSpellTenguDouKaifuu` | 風符「天狗道の開風」 |
| card 206 | `AyaSpellGensouFuubi` | 「幻想風靡」 |
| card 211 | `AyaSpellKamaitachiBailing` | 魔獣「鎌鼬ベーリング」 |
| card 212 | `AyaSpellSarutahikoGuidance` | 突風「猿田彦の先導」 |
| story 0 | `AyaStorySarutahikoGuidance` | 突風「猿田彦の先導」 |
| story 4 | `AyaStoryHyouyouSen` | 旋符「飄妖扇」 |
| story 8 | `AyaStoryToriiTsumuji` | 旋風「鳥居つむじ風」 |
| story 12 | `AyaStoryGensouFuubi` | 「幻想風靡」 |

## Komachi

| Card or record | Enumerator stem | Game name |
| --- | --- | --- |
| card 100 | `KomachiSkillMayowazuIkitaHitodama` | 迷わず生きた人霊 |
| card 101 | `KomachiSkillJibakurei` | 浮かばれない地縛霊 |
| card 102 | `KomachiSkillDakkonNoGi` | 脱魂の儀 |
| card 103 | `KomachiSkillLazyFuyuurei` | 怠惰に生きた浮遊霊 |
| card 104 | `KomachiSkillReaperScythe` | 死神の大鎌 |
| card 105 | `KomachiSkillShideNoKaze` | 死出の風 |
| card 106 | `KomachiSkillMugenNoMichi` | 無間の道 |
| card 107 | `KomachiSkillLonelyJibakurei` | 寂しがり屋の緊縛霊 |
| card 108 | `KomachiSkillPassingHitodama` | 通りすがりの人霊 |
| card 110 | `KomachiSkillTrialWelcome` | お迎え体験版 |
| card 200 | `KomachiSpellRiverFlow` | 舟符「河の流れのように」 |
| card 201 | `KomachiSpellShortLife` | 薄命「余命幾許も無し」 |
| card 202 | `KomachiSpellWanderingFuyuurei` | 霊符「何処にでもいる浮遊霊」 |
| card 203 | `KomachiSpellYaegiriFerry` | 死歌「八重霧の渡し」 |
| card 204 | `KomachiSpellFushakuShinmyou` | 換命「不惜身命、可惜身命」 |
| card 205 | `KomachiSpellGrudgeJibakurei` | 恨符「未練がましい緊縛霊」 |
| card 206 | `KomachiSpellSenbetsuScythe` | 死符「死者選別の鎌」 |
| card 211 | `KomachiSpellMugenNoHazama` | 地獄「無間の狭間」 |
| story 0 | `KomachiStoryAwakenedJibakurei` | 霊符「古き地縛霊の目覚め」 |
| story 4 | `KomachiStorySenbetsuScythe` | 死符「死者選別の鎌」 |
| story 8 | `KomachiStorySoulGame` | 魂符「魂の遊戯」 |

## Iku

| Card or record | Enumerator stem | Game name |
| --- | --- | --- |
| card 100 | `IkuSkillRyuugyoStrike` | 龍魚の一撃 |
| card 101 | `IkuSkillHagoromoWater` | 羽衣は水の如く |
| card 102 | `IkuSkillRyuugyoWrath` | 龍魚の怒り |
| card 103 | `IkuSkillStaticHomingBullet` | 静電誘導弾 |
| card 104 | `IkuSkillRyuujinStrike` | 龍神の一撃 |
| card 105 | `IkuSkillHagoromoWind` | 羽衣は風の如く |
| card 106 | `IkuSkillRyuujinWrath` | 龍神の怒り |
| card 107 | `IkuSkillRyuujinLightning` | 龍神の稲光り |
| card 111 | `IkuSkillDragonEye` | 龍の眼 |
| card 200 | `IkuSpellRaikoDan` | 電符「雷鼓弾」 |
| card 201 | `IkuSpellRyuugyoDrill` | 魚符「龍魚ドリル」 |
| card 202 | `IkuSpellElekiRyuuguu` | 雷符「エレキテルの龍宮」 |
| card 203 | `IkuSpellKouryuuBreath` | 光星「光龍の吐息」 |
| card 206 | `IkuSpellThunderFishSwarm` | 雷魚「雷雲魚遊泳弾」 |
| card 207 | `IkuSpellHagoromoSky` | 羽衣「羽衣は空の如く」 |
| card 209 | `IkuSpellThunderThornfish` | 棘符「雷雲棘魚」 |
| card 210 | `IkuSpellRyuuguuMessengerSwarm` | 龍魚「龍宮の使い遊泳弾」 |
| story 0 | `IkuStoryDragonEyes` | 光珠「龍の光る眼」 |
| story 4 | `IkuStoryKaminariHome` | 雷符「神鳴り様の住処」 |
| story 8 | `IkuStoryThunderThornfish` | 棘符「雷雲棘魚」 |
| story 12 | `IkuStoryThunderGarden` | 雲界「玄雲海の雷庭」 |

## Tenshi

| Card or record | Enumerator stem | Game name |
| --- | --- | --- |
| card 100 | `TenshiSkillKongiNoKen` | 坤儀の剣 |
| card 101 | `TenshiSkillPunishmentPillar` | 天罰の石柱 |
| card 102 | `TenshiSkillHisouNoIkou` | 非想の威光 |
| card 103 | `TenshiSkillHisouNoKen` | 非想の剣 |
| card 104 | `TenshiSkillSixQuakes` | 六震-相- |
| card 105 | `TenshiSkillGuardianKeystone` | 守りの要 |
| card 106 | `TenshiSkillHeavenEarthPress` | 天地プレス |
| card 107 | `TenshiSkillScarletThoughtSword` | 緋想の剣 |
| card 200 | `TenshiSpellFujouDojouNoKen` | 地符「不譲土壌の剣」 |
| card 201 | `TenshiSpellHisouHiHisouNoKen` | 非想「非想非非想の剣」 |
| card 202 | `TenshiSpellTendouZehiNoKen` | 天符「天道是非の剣」 |
| card 203 | `TenshiSpellSenyuuKourakuNoKen` | 地震「先憂後楽の剣」 |
| card 204 | `TenshiSpellTenkeiKishouNoKen` | 気符「天啓気象の剣」 |
| card 205 | `TenshiSpellKanameishiPress` | 要石「天地開闢プレス」 |
| card 206 | `TenshiSpellMunenMusou` | 気符「無念無想の境地」 |
| card 207 | `TenshiSpellScarletWeatherRhapsody` | 「全人類の緋想天」 |
| story 0 | `TenshiStorySkyStone` | 要石「天空の霊石」 |
| story 4 | `TenshiStoryMotherEarth` | 乾坤「荒々しくも母なる大地よ」 |
| story 8 | `TenshiStoryEarthCalmingStone` | 霊想「大地を鎮める石」 |
| story 12 | `TenshiStoryWorldOverlook` | 天地「世界を見下ろす遥かなる大地よ」 |
| story 16 | `TenshiStoryScarletWeatherRhapsody` | 「全人類の緋想天」 |
