CREATE TABLE IF NOT EXISTS books (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    title TEXT NOT NULL,
    author TEXT NOT NULL,
    isbn TEXT UNIQUE NOT NULL,
    published_date DATE NOT NULL,
    pages INTEGER NOT NULL,
    tag TEXT NOT NULL,
    created_at TIMESTAMP DEFAULT (datetime('now', 'localtime')),
    avalible INTEGER DEFAULT 1,
    total INTEGER DEFAULT 1,
    publisher TEXT NOT NULL,
    description TEXT NOT NULL
);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('C++ Primer', 'Stanley B. Lippman', '978-7-115-42922-0', '2013-07-01', 976, 'Programming', 'Addison-Wesley','C++ Primer is a comprehensive introduction to the C++ programming language, covering both basic and advanced topics.', 5);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag,publisher, description, total)
VALUES ('Effective C++', 'Scott Meyers', '978-7-115-42923-7', '2005-03-01', 320, 'Programming',  'Addison-Wesley', 'Effective C++ provides 55 specific ways to improve your programs and designs, focusing on practical programming techniques.', 3);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag,publisher,  description, total)
VALUES ('Design Patterns: Elements of Reusable Object-Oriented Software', 'Erich Gamma, Richard Helm, Ralph Johnson, John Vlissides', '978-7-115-42924-4', '1994-10-31', 395, 'Software Engineering', 'Addison-Wesley', 'This book introduces the concept of design patterns in software engineering, providing solutions to common design problems.', 4);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag,publisher, description, total)
VALUES ('Clean Code: A Handbook of Agile Software Craftsmanship', 'Robert C. Martin', '978-7-115-42925-1', '2008-08-01', 464, 'Software Engineering', 'Prentice Hall', 'Clean Code emphasizes the importance of writing clean, maintainable code and provides practical advice on how to achieve it.', 2);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag,publisher, description, total)
VALUES ('The Pragmatic Programmer: Your Journey to Mastery', 'Andrew Hunt, David Thomas', '978-7-115-42926-8', '1999-10-20', 352, 'Programming', 'Addison-Wesley', 'The Pragmatic Programmer offers practical advice and tips for software developers to improve their coding skills and career.', 6);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag,publisher, description, total)
VALUES ('毁掉一个人一生的不是失败，而是放弃《刻意练习：如何从新手到大师》', '安德斯艾利克森（Anders Ericsson）, 罗伯特普尔（Robert Pool）', '978-7-115-42927-5', '2016-09-01', 320, 'Self-Improvement', '未知出版社', '本书揭示了刻意练习的原则，解释了为什么天赋并非成功的唯一因素，并提供了实用的方法来提升个人技能。', 7);

-- 百合小说
INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('少女终末旅行', 'つくみず', '978-4-04-734479-9', '2014-02-27', 160, '百合/漫画', 'KADOKAWA', '在文明衰败的世界里，两名少女驾驶着军用卡车在荒废的都市中旅行，寻找着未知的终点。一部充满温暖与孤独的百合作品。', 3);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('Citrus(柑橘味香气)', 'サブロウタ', '978-4-09-157221-2', '2013-11-30', 180, '百合/漫画', '小学馆', '从未有过恋爱经验的女子高中生雅（Yuzu），被迫转学到女子高中，并与严厉的学生会长芽衣（Mei）成为义理姐妹。两人之间逐渐滋生的感情，酸甜的青春百合故事。', 4);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('轻声密语', '池田学志', '978-4-04-734578-9', '2009-05-23', 170, '百合/漫画', 'ASCII Media Works', '女子高中生的纯爱故事，讲述了几位少女之间复杂而细腻的情感关系。', 2);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('安达与岛村', '入间人间', '978-4-04-912089-5', '2013-03-10', 280, '百合/轻小说', '电击文库', '两个女高中生之间的微妙关系，从平淡的日常开始，逐渐发展成深刻的情感羁绊。入间人间的经典百合轻小说作品。', 5);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('转生王女与天才千金的魔法革命', '鸭志田一', '978-4-04-913456-7', '2020-02-07', 320, '百合/轻小说', '电击文库', '被称为『无法使用魔法的王女』的安妮丝，与邻国的天才千金尤菲莉亚相遇。两人在魔法研究的过程中，逐渐产生超越友谊的情感。', 4);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('少女波子汽水', '石田拓实', '978-4-06-349501-2', '2015-07-06', 200, '百合/漫画', '讲谈社', '夏日的海滨小镇，两名少女之间纯真而苦涩的青春物语。', 3);

-- 青春小说
INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('春物|我的青春恋爱物语果然有问题(1)', '渡航', '978-4-04-891959-3', '2011-03-18', 380, '青春/轻小说', 'GA文库', '有着扭曲性格的高中生比企谷八幡，被老师强行塞进了侍奉部，与冰雪女王雪之下雪乃和优美少女由比滨结衣一起解决校园问题。充满讽刺与思考的青春故事。', 6);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('狼少女与黑王子', '友田内铃音', '978-4-09-134698-7', '2011-04-26', 192, '青春/漫画', '小学馆', '为了在朋友面前炫耀而谎称有男朋友的绘里香，把在街上拍到的帅气体贴的照片中的男生谎称是自己的男友，然而这个男生竟然是同校的超S王子...!?', 4);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('月刊少女野崎君', '椿泉', '978-4-06-341873-4', '2011-11-25', 180, '青春/漫画', '白泉社', '女高中生佐仓千代鼓起勇气向暗恋对象野崎君告白，却意外发现他竟然是人气少女漫画家！从此佐仓成为了他的漫画助手，展开了一段爆笑的青春故事。', 5);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('一周的朋友', '叶月抹茶', '978-4-06-341872-7', '2012-03-23', 170, '青春/漫画', '白泉社', '拥有关于朋友的记忆只能维持一周这一特殊病症的女高中生藤宫香织，与想要成为她朋友的少年长谷祐树之间温暖而感人的青春故事。', 3);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('青春猪头少年不会梦到兔女郎学姐', '鸭志田一', '978-4-04-912089-5', '2014-09-10', 340, '青春/轻小说', '电击文库', '高中生咲太遇到了穿着兔女郎服装的樱岛麻衣，她因为『青春期症候群』而逐渐被人遗忘。一段关于青春、成长与爱情的奇幻故事。', 5);

-- 轻小说
INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('刀剑神域(1) Aincrad篇', '川原砾', '978-4-04-870439-6', '2009-04-10', 360, '轻小说/游戏', '电击文库', '完全潜行型VRMMORPG『Sword Art Online』成为了死亡游戏。玩家桐人必须在虚拟世界中战斗，才能回到现实世界。', 8);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('无头骑士异闻录 DuRaRaRa!!(1)', '成田良悟', '978-4-8402-3601-3', '2004-04-01', 340, '轻小说/都市', '电击文库', '在池袋这个混乱的都市里，无头骑士、情报贩子、暴走族等各种奇特人物交织出的超群像轻小说。', 5);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('凉宫春日的忧郁', '谷川流', '978-4-04-429201-4', '2003-06-06', 290, '轻小说/校园', '角川文库', '平凡的高中生阿虚，遇到了名为凉宫春日的神秘少女，加入了SOS团，从此被卷入各种不可思议的事件中。影响一代轻小说的经典之作。', 6);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('零之使魔(1)', '山口升', '978-4-8401-1319-6', '2004-06-25', 280, '轻小说/奇幻', 'MF文库J', '平凡的高中生才人，被召唤到异世界成为了名为露易丝的魔法使的使魔。一段奇幻的异世界冒险故事。', 4);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('魔法科高中的劣等生(1)', '佐岛勤', '978-4-04-886764-7', '2011-07-08', 390, '轻小说/科幻', '电击文库', '在魔法已成为科学技术的世界中，被评判为劣等生的达也，实则拥有极强的战斗能力。一部融合魔法与科幻的轻小说。', 5);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('为美好的世界献上祝福！(1)', '晓夏目', '978-4-04-892651-5', '2013-09-01', 260, '轻小说/搞笑', '角川文库', '家里蹲佐藤和真死后转生到异世界，带着无用女神阿克娅、智力为零的魔法师惠惠、无法治疗的圣骑士达克妮斯，开始了爆笑的冒险生活。', 6);

-- 动漫小说
INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('你的名字。', '新海诚', '978-4-06-295414-7', '2016-06-18', 250, '动漫/小说', '角川文库', '住在深山的少女三叶和住在东京的少年泷，在梦中互换了身体。一段跨越时空的恋爱故事，新海诚经典动画作品的小说版。', 7);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('秒速五厘米', '新海诚', '978-4-19-862357-8', '2007-11-16', 180, '动漫/小说', '德间书店', '关于距离与思念的物语。少年少女的相遇、别离与成长，新海诚唯美风格的作品。', 4);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('言叶之庭', '新海诚', '978-4-06-138826-6', '2013-10-31', 200, '动漫/小说', '角川文库', '在雨日的庭园，15岁少年与27岁女性偶然相遇，一段关于孤独、理解与成长的温柔故事。', 3);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('紫罗兰永恒花园', '晓佳奈', '978-4-04-892888-5', '2015-12-25', 280, '动漫/轻小说', '京都动画', '曾是军中『自动手记人偶』的少女薇尔莉特，在战后成为了代笔写信的写手。通过他人的文字，逐渐理解『我爱你』的含义。感人至深的作品。', 6);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('轻音少女官方漫画精选集', 'kakifly', '978-4-04-857460-2', '2009-10-27', 170, '动漫/漫画', '芳文社', '平泽唯、秋山澪、田井中律、琴吹紬四位少女组成的轻音部，度过充满音乐与欢笑的高中生活。', 5);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('哆啦A梦秘密道具大百科', '藤子·F·不二雄', '978-4-09-142691-7', '2005-03-01', 250, '动漫/百科', '小学馆', '介绍哆啦A梦中出现的各种秘密道具，充满想象力的动漫经典。', 4);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('EVA 新世纪福音战士新剧场版：序 官方指南', 'Khara', '978-4-04-854162-8', '2007-09-28', 150, '动漫/设定集', '角川书店', '《新世纪福音战士新剧场版：序》的官方解析资料集，包含详细设定和制作访谈。', 3);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('鬼灭之刃(1)', '吾峠呼世晴', '978-4-08-880801-8', '2016-06-08', 200, '动漫/漫画', '集英社', '大正时代，少年灶门炭治郎为了拯救变成鬼的妹妹，踏上了斩鬼之路。感人的兄妹情与激烈的战斗场面。', 8);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('进击的巨人(1)', '谏山创', '978-4-06-384639-0', '2013-09-17', 190, '动漫/漫画', '讲谈社', '人类生活在三层巨大的墙壁内，以抵御巨人的侵害。少年艾伦目睹母亲被巨人吞食后，发誓要消灭所有巨人。', 7);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('Re:从零开始的异世界生活(1)', '长月达平', '978-4-04-865075-3', '2014-01-24', 320, '轻小说/动漫', 'MF文库J', '被召唤到异世界的菜月昴，拥有死亡回溯的能力。为了拯救重要的人，他在无数次死亡中寻找希望的分支。', 5);

INSERT OR IGNORE INTO books (title, author, isbn, published_date, pages, tag, publisher, description, total)
VALUES ('Overlord(1) 不死者之王', '丸山黄金', '978-4-04-866203-9', '2012-07-30', 300, '轻小说/动漫', '电击文库', 'MMORPG『YGGDRASIL』关服时刻，主角铃木悟留在游戏中，来到了异世界。作为骷髅法师安兹·乌尔·恭，开始征服这个世界。', 4);
