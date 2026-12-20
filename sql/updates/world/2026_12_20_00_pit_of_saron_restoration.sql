-- Pit of Saron restoration for DemonCore Legion 7.3.5.
-- Gauntlet and cinematic behavior informed by AzerothCore WotLK.
-- Reference: https://github.com/azerothcore/azerothcore-wotlk
-- Adapted for DemonCore's Legion scripts and database schema.
-- Gameplay tested in Timewalking.
-- Normal and Heroic difficulty behavior remains unverified.
-- Custom creature entry 990001 requires maintainer review.

-- REVIEW CANDIDATE: apply only to a disposable clean database after preflight.
-- One-time migration; not safe to rerun. Do not apply to the already repaired server.
-- Check custom entry 990001 is unused in all creature tables, no existing 36848
-- spawns on map 658, ending groups 21-23 unused for the four actors, and
-- original spawn GUID/entry pairs match. Confirm schema and transactional engines.
-- Verify upstream GUID allocation and custom entry policy before merging.
-- Icicle positions adapted from AzerothCore Pit of Saron reference.
START TRANSACTION;


INSERT INTO creature_text
(CreatureID, GroupID, ID, Text, Type, Language,
 Probability, Emote, Duration, Sound, BroadcastTextID)
SELECT
36794, 1, 0,
'Worthless gnat! Death is all that awaits you!',
14, 0, 100, 0, 0, 16753, 0
WHERE NOT EXISTS
(
    SELECT 1 FROM creature_text
    WHERE CreatureID = 36794 AND GroupID = 1
);

INSERT INTO creature_text
(CreatureID, GroupID, ID, Text, Type, Language,
 Probability, Emote, Duration, Sound, BroadcastTextID)
SELECT
36794, 2, 0,
'Do not think that I shall permit you entry into my master''s sanctum so easily. Pursue me if you dare.',
14, 0, 100, 0, 0, 16754, 0
WHERE NOT EXISTS
(
    SELECT 1 FROM creature_text
    WHERE CreatureID = 36794 AND GroupID = 2
);

DELETE FROM creature
WHERE map = 658 AND (guid,id) IN ((132566,36893),(132717,36840),(132581,36892),(132734,36840),(132587,36893),(132656,36893),(132842,36840),(132703,36892),(132619,36840),(132784,36893),(132568,36842),(132534,36841),(132755,36841),(132741,36841),(132550,36842));



UPDATE creature_template
SET ScriptName = 'npc_pos_icicle_trigger'
WHERE entry = 36848;

INSERT INTO creature
(id,map,zoneId,areaId,spawnMask,phaseMask,PhaseId,
 modelid,equipment_id,position_x,position_y,
 position_z,orientation,spawntimesecs,curhealth)
VALUES
(36848,658,4813,4813,6,1,'',11686,0,1069.45,-62.9611,633.487,5.62209,300,42),
(36848,658,4813,4813,6,1,'',11686,0,1067.64,83.5788,631.246,1.75793,300,42),
(36848,658,4813,4813,6,1,'',11686,0,957.65,-104.435,594.986,5.84201,300,42),
(36848,658,4813,4813,6,1,'',11686,0,1071.36,71.4207,631.02,0.905772,300,42),
(36848,658,4813,4813,6,1,'',11686,0,1063.58,61.5467,632.006,2.0014,300,42),
(36848,658,4813,4813,6,1,'',11686,0,1071.73,49.6449,630.645,1.83254,300,42),
(36848,658,4813,4813,6,1,'',11686,0,1069.97,35.4211,629.795,3.41119,300,42),
(36848,658,4813,4813,6,1,'',11686,0,1081.9,27.8284,630.615,1.65583,300,42),
(36848,658,4813,4813,6,1,'',11686,0,1072.59,16.2381,634.224,1.84432,300,42),
(36848,658,4813,4813,6,1,'',11686,0,1077.48,2.70322,634.39,0.956822,300,42),
(36848,658,4813,4813,6,1,'',11686,0,1068.65,-9.91327,633.787,0.16357,300,42),
(36848,658,4813,4813,6,1,'',11686,0,1075.39,-21.0343,632.921,1.25135,300,42),
(36848,658,4813,4813,6,1,'',11686,0,1060.44,-26.7372,634.149,2.97922,300,42),
(36848,658,4813,4813,6,1,'',11686,0,1069.47,-39.8899,633.694,1.25527,300,42),
(36848,658,4813,4813,6,1,'',11686,0,1059.5,-53.0283,633.732,1.49482,300,42),
(36848,658,4813,4813,6,1,'',11686,0,1060.01,-71.2702,633.754,1.29847,300,42),
(36848,658,4813,4813,6,1,'',11686,0,1039.38,-103.634,629.478,1.88359,300,42),
(36848,658,4813,4813,6,1,'',11686,0,1045.06,-116.863,628.813,0.359921,300,42),
(36848,658,4813,4813,6,1,'',11686,0,1031.18,-120.585,626.813,0.568052,300,42),
(36848,658,4813,4813,6,1,'',11686,0,1025.79,-133.448,624.741,0.0653972,300,42),
(36848,658,4813,4813,6,1,'',11686,0,1011.79,-133.339,621.58,6.16794,300,42),
(36848,658,4813,4813,6,1,'',11686,0,999.664,-137.534,616.744,5.48072,300,42),
(36848,658,4813,4813,6,1,'',11686,0,999.291,-125.691,614.914,0.363851,300,42),
(36848,658,4813,4813,6,1,'',11686,0,986.026,-130.328,608.756,5.09195,300,42),
(36848,658,4813,4813,6,1,'',11686,0,981.524,-123.391,604.768,4.98592,300,42),
(36848,658,4813,4813,6,1,'',11686,0,970.905,-125.074,600.073,4.38509,300,42),
(36848,658,4813,4813,6,1,'',11686,0,969.434,-113.96,597.206,6.22685,300,42),
(36848,658,4813,4813,6,1,'',11686,0,954.362,-117.255,595.956,0.1675,300,42);



CREATE TEMPORARY TABLE voice_template
LIKE creature_template;

INSERT INTO voice_template
SELECT * FROM creature_template
WHERE entry = 32780;

UPDATE voice_template
SET entry = 990001,
    npcflag = 0,
    npcflag2 = 0,
    faction = 35,
    lootid = 0,
    AIName = '',
    ScriptName = '',
    VehicleId = 0;

INSERT INTO creature_template
SELECT * FROM voice_template;

CREATE TEMPORARY TABLE voice_wdb
LIKE creature_template_wdb;

INSERT INTO voice_wdb
SELECT * FROM creature_template_wdb
WHERE Entry = 32780;

UPDATE voice_wdb
SET Entry = 990001,
    Name1 = 'Scourgelord Tyrannus';

INSERT INTO creature_template_wdb
SELECT * FROM voice_wdb;

INSERT INTO creature_text
(
    CreatureID, GroupID, ID, Text,
    Type, Language, Probability, Emote,
    Duration, Sound, BroadcastTextID,
    MinTimer, MaxTimer, SpellID, comment
)
SELECT
    990001, GroupID - 3, ID, Text,
    Type, Language, Probability, Emote,
    Duration, Sound, BroadcastTextID,
    MinTimer, MaxTimer, SpellID,
    'Pit of Saron Tyrannus voice'
FROM creature_text
WHERE CreatureID = 36658
AND GroupID IN (3,4,5);


DROP TEMPORARY TABLE voice_template;
DROP TEMPORARY TABLE voice_wdb;
INSERT INTO creature_text (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextID`, `MinTimer`, `MaxTimer`, `SpellID`, `comment`)
VALUES
(37580, 21, 0, 'Brave champions, we owe you our lives, our freedom... Though it be a tiny gesture in the face of this enormous debt, I pledge that from this day forth, all will know of your deeds, and the blazing path of light you cut through the shadow of this dark citadel.', 14, 0, 100, 0, 0, 17151, 0, 0, 0, 0, 'Gorkun SAY_GORKUN_OUTRO_1'),
(37580, 22, 0, 'This day will stand as a testament not only to your valor, but to the fact that no foe, not even the Lich King himself, can stand when Alliance and Horde set aside their differences and ---', 14, 0, 100, 0, 0, 0, 0, 0, 0, 0, 'Gorkun SAY_GORKUN_OUTRO_2'),
(37581, 21, 0, 'Brave champions, we owe you our lives, our freedom... Though it be a tiny gesture in the face of this enormous debt, I pledge that from this day forth, all will know of your deeds, and the blazing path of light you cut through the shadow of this dark citadel.', 14, 0, 100, 0, 0, 17151, 0, 0, 0, 0, 'Gorkun SAY_GORKUN_OUTRO_1'),
(37581, 22, 0, 'This day will stand as a testament not only to your valor, but to the fact that no foe, not even the Lich King himself, can stand when Alliance and Horde set aside their differences and ---', 14, 0, 100, 0, 0, 0, 0, 0, 0, 0, 'Gorkun SAY_GORKUN_OUTRO_2'),
(38188, 21, 0, 'Heroes, to me!', 14, 0, 100, 0, 0, 16614, 0, 0, 0, 0, 'Jaina SAY_JAYNA_OUTRO_3'),
(38188, 22, 0, 'The Frost Queen is gone. We must keep moving - our objective is near.', 12, 0, 100, 0, 0, 16615, 0, 0, 0, 0, 'Jaina SAY_JAYNA_OUTRO_4'),
(38188, 23, 0, 'I... I could not save them... Damn you, Arthas! DAMN YOU!', 12, 0, 100, 0, 0, 16616, 0, 0, 0, 0, 'Jaina SAY_JAYNA_OUTRO_5'),
(38189, 21, 0, 'Take cover behind me! Quickly!', 14, 0, 100, 0, 0, 17037, 0, 0, 0, 0, 'Sylvanas SAY_SYLVANAS_OUTRO_3'),
(38189, 22, 0, 'I thought he''d never shut up. At last, Sindragosa silenced that long-winded fool. To the Halls of Reflection, champions! Our objective is near... I can sense it.', 12, 0, 100, 0, 0, 17036, 0, 0, 0, 0, 'Sylvanas SAY_SYLVANAS_OUTRO_4');

COMMIT;
