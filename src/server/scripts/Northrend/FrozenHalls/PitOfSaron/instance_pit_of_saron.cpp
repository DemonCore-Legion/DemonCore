/*
 * Copyright (C) 2008-2011 TrinityCore <http://www.trinitycore.org/>
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "pit_of_saron.h"
#include "TemporarySummon.h"
#include "CreatureAI.h"
#include <list>

// positions for Martin Victus (37591) and Gorkun Ironskull (37592)
Position const SlaveLeaderPos  = {689.7158f, -104.8736f, 513.7360f, 0.0f};
// position for Jaina and Sylvanas
Position const EventLeaderPos2 = {1065.983f, 94.954f, 630.997f, 2.247f};

enum 
{
    NPC_TYRANNUS_INTRO              = 36794,
};

class instance_pit_of_saron : public InstanceMapScript
{
public:
    instance_pit_of_saron() : InstanceMapScript(PoSScriptName, 658) {}

    struct instance_pit_of_saron_InstanceScript : public InstanceScript
    {
        instance_pit_of_saron_InstanceScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(MAX_ENCOUNTER);
            _teamInInstance = 0;
            _gauntletState = NOT_STARTED;
            _gauntletPhase = 0;
            _icicleTimer = 4000;
        }

        void OnPlayerEnter(Player* player) override
        {
            if (!_teamInInstance)
                _teamInInstance = player->GetTeam();
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            switch (go->GetEntry())
            {
                case 201848:
                    _endingGate = go->GetGUID();
                    if (GetBossState(DATA_TYRANNUS) == DONE &&
                        !_endingPhase)
                        HandleGameObject(_endingGate, true);
                    break;

                case GO_ICE_WALL:
                    uiIceWall = go->GetGUID();
                    if (GetBossState(DATA_GARFROST) == DONE && GetBossState(DATA_ICK) == DONE)
                        HandleGameObject(uiIceWall, true);
                    break;
            }
        }

        void OnCreatureCreate(Creature* creature) override
        {
            switch (creature->GetEntry())
            {
                case NPC_GARFROST:
                    _garfrostGUID = creature->GetGUID();
                    break;
                case NPC_KRICK:
                    _krickGUID = creature->GetGUID();
                    break;
                case NPC_ICK:
                    _ickGUID = creature->GetGUID();
                    break;
                case NPC_TYRANNUS:
                    // Never replace the real boss GUID with the cinematic rider.
                    if (TempSummon* summon = creature->ToTempSummon())
                        if (Unit* owner = ObjectAccessor::GetUnit(*creature, summon->GetSummonerGUID()))
                            if (owner->GetEntry() == NPC_TYRANNUS_EVENTS)
                                break;

                    _tyrannusGUID = creature->GetGUID();
                    break;
                case NPC_RIMEFANG:
                    _rimefangGUID = creature->GetGUID();
                    break;
                case NPC_TYRANNUS_EVENTS:
                    _tyrannusEventGUID = creature->GetGUID();
                    break;
                case NPC_SYLVANAS_PART1:
                    if (_teamInInstance == ALLIANCE)
                        creature->UpdateEntry(NPC_JAINA_PART1, ALLIANCE);
                    _jainaOrSylvanas1GUID = creature->GetGUID();
                    break;
                case NPC_SYLVANAS_PART2:
                    if (_teamInInstance == ALLIANCE)
                        creature->UpdateEntry(NPC_JAINA_PART2, ALLIANCE);
                    _jainaOrSylvanas2GUID = creature->GetGUID();
                    break;
                case NPC_KILARA:
                    if (_teamInInstance == ALLIANCE)
                       creature->UpdateEntry(NPC_ELANDRA, ALLIANCE);
                    break;
                case NPC_KORALEN:
                    if (_teamInInstance == ALLIANCE)
                       creature->UpdateEntry(NPC_KORLAEN, ALLIANCE);
                    break;
                case NPC_CHAMPION_1_HORDE:
                    if (_teamInInstance == ALLIANCE)
                       creature->UpdateEntry(NPC_CHAMPION_1_ALLIANCE, ALLIANCE);
                    break;
                case NPC_CHAMPION_2_HORDE:
                    if (_teamInInstance == ALLIANCE)
                       creature->UpdateEntry(NPC_CHAMPION_2_ALLIANCE, ALLIANCE);
                    break;
                case NPC_CHAMPION_3_HORDE: // No 3rd set for Alliance?
                    if (_teamInInstance == ALLIANCE)
                       creature->UpdateEntry(NPC_CHAMPION_2_ALLIANCE, ALLIANCE);
                    break;
                case NPC_HORDE_SLAVE_1:
                    if (_teamInInstance == ALLIANCE)
                       creature->UpdateEntry(NPC_ALLIANCE_SLAVE_1, ALLIANCE);
                    break;
                case NPC_HORDE_SLAVE_2:
                    if (_teamInInstance == ALLIANCE)
                       creature->UpdateEntry(NPC_ALLIANCE_SLAVE_2, ALLIANCE);
                    break;
                case NPC_HORDE_SLAVE_3:
                    if (_teamInInstance == ALLIANCE)
                       creature->UpdateEntry(NPC_ALLIANCE_SLAVE_3, ALLIANCE);
                    break;
                case NPC_HORDE_SLAVE_4:
                    if (_teamInInstance == ALLIANCE)
                       creature->UpdateEntry(NPC_ALLIANCE_SLAVE_4, ALLIANCE);
                    break;
                case NPC_FREED_SLAVE_1_HORDE:
                    if (_teamInInstance == ALLIANCE)
                        creature->UpdateEntry(NPC_FREED_SLAVE_1_ALLIANCE, ALLIANCE);
                    break;
                case NPC_FREED_SLAVE_2_HORDE:
                    if (_teamInInstance == ALLIANCE)
                        creature->UpdateEntry(NPC_FREED_SLAVE_2_ALLIANCE, ALLIANCE);
                    break;
                case NPC_FREED_SLAVE_3_HORDE:
                    if (_teamInInstance == ALLIANCE)
                        creature->UpdateEntry(NPC_FREED_SLAVE_3_ALLIANCE, ALLIANCE);
                    break;
                case NPC_RESCUED_SLAVE_HORDE:
                    if (_teamInInstance == ALLIANCE)
                        creature->UpdateEntry(NPC_RESCUED_SLAVE_ALLIANCE, ALLIANCE);
                    break;
                case NPC_MARTIN_VICTUS_1:
                    if (_teamInInstance == ALLIANCE)
                        creature->UpdateEntry(NPC_MARTIN_VICTUS_1, ALLIANCE);
                    break;
                case NPC_MARTIN_VICTUS_END:
                    if (_teamInInstance == ALLIANCE)
                        creature->UpdateEntry(NPC_MARTIN_VICTUS_END, ALLIANCE);
                    break;
                default:
                    break;
            }
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            switch (type)
            {
                case DATA_ICK:
                    if (state == DONE)
                    {
                        if (GetBossState(DATA_GARFROST)==DONE)
                            HandleGameObject(uiIceWall,true);
                    }
                    break;
                case DATA_GARFROST:
                    if (state == DONE)
                    {
                        if (Creature* summoner = instance->GetCreature(_garfrostGUID))
                        {
                            if (_teamInInstance == ALLIANCE)
                            {
                                Creature* pMartin = summoner->SummonCreature(NPC_MARTIN_VICTUS_1, 695.46f, -156.31f, 528.061f, 4.77f, TEMPSUMMON_DEAD_DESPAWN, 0);
                                pMartin->GetMotionMaster()->MovePoint(0, pMartin->GetPositionX() + 15, pMartin->GetPositionY() - 5, pMartin->GetPositionZ());
                            }
                            else
                            {
                                Creature* pGorkun = summoner->SummonCreature(NPC_GORKUN_IRONSKULL_1, 695.46f, -156.31f, 528.061f, 4.77f, TEMPSUMMON_DEAD_DESPAWN, 0);
                                pGorkun->GetMotionMaster()->MovePoint(0, pGorkun->GetPositionX() + 15, pGorkun->GetPositionY() - 5, pGorkun->GetPositionZ());
                            }    
                        }
                    }
                    break;
                case DATA_TYRANNUS:
                {
                    if (state == DONE)
                    {
                        if (Creature* summoner = instance->GetCreature(_tyrannusGUID))
                        {
                            if (_teamInInstance == ALLIANCE)
                                {
    if (Creature* faction = summoner->SummonCreature(
        NPC_JAINA_PART2, EventLeaderPos2,
        TEMPSUMMON_MANUAL_DESPAWN))
        StartEnding(faction);
}
                            else
                                {
    if (Creature* faction = summoner->SummonCreature(
        NPC_SYLVANAS_PART2, EventLeaderPos2,
        TEMPSUMMON_MANUAL_DESPAWN))
        StartEnding(faction);
}
                        }
                    }
                    if (state == IN_PROGRESS)
                    {
                        if (Creature* summoner = instance->GetCreature(_tyrannusGUID))
                        {
                            if (_teamInInstance == ALLIANCE)
                                summoner->SummonCreature(NPC_MARTIN_VICTUS_END, 1060.955f, 107.274f, 629.424f, 2.084f, TEMPSUMMON_DEAD_DESPAWN, 0);
                            else
                                summoner->SummonCreature(NPC_GORKUN_IRONSKULL_END, 1060.955f, 107.274f, 629.424f, 2.084f, TEMPSUMMON_DEAD_DESPAWN, 0);
                        }
                    }
                    break;
                }
                default:
                    break;
            }
            return true;
        }

        void ProtectEndingActor(Creature* actor)
        {
            actor->SetReactState(REACT_PASSIVE);
            actor->SetFlag(UNIT_FIELD_FLAGS,
                UNIT_FLAG_NON_ATTACKABLE |
                UNIT_FLAG_NOT_SELECTABLE);
        }

        void StartEnding(Creature* faction)
        {
            _endingFaction = faction->GetGUID();
            ProtectEndingActor(faction);
            _endingPhase = 1;
            _endingTimer = 4000;
        }

        void UpdateEnding(uint32 diff)
        {
            if (!_endingPhase)
                return;

            if (_endingTimer > diff)
            {
                _endingTimer -= diff;
                return;
            }

            Creature* faction =
                instance->GetCreature(_endingFaction);

            if (!faction)
            {
                _endingPhase = 0;
                return;
            }

            bool alliance = _teamInInstance == ALLIANCE;

            Creature* leader =
                instance->GetCreature(_endingSlaveLeader);

            Creature* dragon =
                instance->GetCreature(_endingDragon);

            switch (_endingPhase)
            {
                case 1:
                {
                    if (Creature* general =
                        faction->SummonCreature(
                            alliance ?
                            NPC_MARTIN_VICTUS_END :
                            NPC_GORKUN_IRONSKULL_END,
                            1060.955f, 107.274f,
                            629.424f, 2.084f,
                            TEMPSUMMON_MANUAL_DESPAWN))
                    {
                        _endingSlaveLeader = general->GetGUID();
                        ProtectEndingActor(general);

                        uint32 const entries[3] = {
                            uint32(alliance ? NPC_FREED_SLAVE_1_ALLIANCE : NPC_FREED_SLAVE_1_HORDE),
                            uint32(alliance ? NPC_FREED_SLAVE_2_ALLIANCE : NPC_FREED_SLAVE_2_HORDE),
                            uint32(alliance ? NPC_FREED_SLAVE_3_ALLIANCE : NPC_FREED_SLAVE_3_HORDE)
                        };

                        static Position const destinations[3] = {
                            {1019.006f,129.684f,628.156f,0.f},
                            {1003.889f,159.652f,628.159f,0.f},
                            {1015.389f,183.650f,628.156f,0.f}
                        };

                        for (uint8 i = 0; i < 48; ++i)
                        {
                            uint8 lane = i % 3;
                            float dx = float(i / 3 % 4) * 2.f;
                            float dy = float(i / 12) * 2.f;

                            if (Creature* slave =
                                general->SummonCreature(
                                    entries[lane],
                                    1055.f + dx,
                                    105.f + dy,
                                    629.f, 0.f,
                                    TEMPSUMMON_MANUAL_DESPAWN))
                            {
                                ProtectEndingActor(slave);
                                _endingSlaves.push_back(
                                    slave->GetGUID());

                                slave->GetMotionMaster()->MovePoint(
                                    0,
                                    destinations[lane].GetPositionX()+dx,
                                    destinations[lane].GetPositionY()+dy,
                                    destinations[lane].GetPositionZ());
                            }
                        }

                        general->AI()->Talk(21);
                        general->GetMotionMaster()->MovePoint(
                            0,1014.670f,158.714f,628.156f);
                    }

                    _endingTimer = 7000;
                    break;
                }

                case 2:
                    if (Creature* sindragosa =
                        faction->SummonCreature(
                            37755,
                            977.224f,164.056f,653.216f,0.f,
                            TEMPSUMMON_MANUAL_DESPAWN))
                    {
                        _endingDragon = sindragosa->GetGUID();
                        ProtectEndingActor(sindragosa);

                        sindragosa->setActive(true);
                        sindragosa->SetCanFly(true);
                        sindragosa->SetDisableGravity(true);
                        sindragosa->SetSpeed(MOVE_FLIGHT, 4.0f);

                        sindragosa->SetDefaultMovementType(IDLE_MOTION_TYPE);
                        sindragosa->GetMotionMaster()->Clear();
                        sindragosa->GetMotionMaster()->MoveIdle();
                        sindragosa->StopMoving();

                        sindragosa->GetMotionMaster()->MoveTakeoff(
                            0, 1017.299f, 168.974f, 665.0453f);
                    }
                    _endingTimer = 7000;
                    break;

                case 3:
                    if (leader)
                        leader->AI()->Talk(22);
                    _endingTimer = alliance ? 7000 : 8000;
                    break;

                case 4:
                    faction->AI()->Talk(21);
                    faction->CastSpell(faction,
                        alliance ? 70623 : 70638, true);
                    _endingTimer = 2000;
                    break;

                case 5:
                    faction->CastSpell(faction,
                        alliance ? 70525 : 70639, true);

                    if (GameObject* barrier =
                        faction->SummonGameObject(
                            203005,
                            1055.49f,115.03f,628.15f,2.08f,
                            0.f,0.f,0.f,1.f,60))
                        _endingBarrier = barrier->GetGUID();

                    // Rescue players still in the arena if the
                    // teleport spell did not move them.
                    for (auto const& reference : instance->GetPlayers())
                    {
                        Player* player = reference.getSource();

                        if (!player || !player->IsAlive() ||
                            player->isGameMaster())
                            continue;

                        if (player->GetDistance(
                            1014.670f, 158.714f, 628.156f) > 90.0f)
                            continue;

                        if (player->GetDistance(
                            faction->GetPositionX(),
                            faction->GetPositionY(),
                            faction->GetPositionZ()) > 5.0f)
                        {
                            player->NearTeleportTo(
                                faction->GetPositionX(),
                                faction->GetPositionY(),
                                faction->GetPositionZ(),
                                faction->GetOrientation());
                        }
                    }

                    _endingTimer = 1500;
                    break;

                case 6:
                    if (dragon && leader)
                    {
                        dragon->SetFacingToObject(leader);
                        dragon->CastSpell(leader, 70521, true);
                    }

                    _endingTimer = 2000;
                    break;

                case 7:
                    if (dragon)
                    {
                        for (ObjectGuid const& guid : _endingSlaves)
                            if (Creature* slave =
                                instance->GetCreature(guid))
                                if (slave->IsAlive())
                                    dragon->Kill(slave);

                        if (leader && leader->IsAlive())
                            dragon->Kill(leader);
                    }

                    _endingTimer = 3000;
                    break;

                case 8:
                    if (dragon)
                    {
                        dragon->SetCanFly(true);
                        dragon->SetDisableGravity(true);

                        dragon->GetMotionMaster()->MovePoint(
                            0, 977.224f, 164.056f, 653.216f, false);
                    }

                    _endingTimer = 4500;
                    break;

                case 9:
                    if (dragon)
                        dragon->DespawnOrUnsummon();

                    if (GameObject* barrier =
                        instance->GetGameObject(_endingBarrier))
                        barrier->Delete();

                    _endingBarrier.Clear();
                    faction->AI()->Talk(22);
                    _endingTimer = 2000;
                    break;

                case 10:
                    faction->GetMotionMaster()->MovePoint(
                        0,1068.709f,208.378f,628.156f);

                    _endingTimer = 7000;
                    break;

                case 11:
                    if (alliance)
                        faction->AI()->Talk(23);

                    HandleGameObject(_endingGate, true);

                    _endingTimer = 60000;
                    break;

                case 12:
                    for (ObjectGuid const& guid : _endingSlaves)
                        if (Creature* slave =
                            instance->GetCreature(guid))
                            slave->DespawnOrUnsummon();

                    _endingSlaves.clear();

                    if (leader)
                        leader->DespawnOrUnsummon();

                    _endingPhase = 0;
                    return;
            }

            ++_endingPhase;
        }

        void OnUnitDeath(Unit* unit) override
        {
            if (unit && _gauntletState == IN_PROGRESS)
                _gauntletPendingDeaths.remove(unit->GetGUID());
        }

        void ClearGauntletIcicles()
        {
            for (ObjectGuid const& guid : _gauntletIcicles)
                if (Creature* icicle = instance->GetCreature(guid))
                    icicle->DespawnOrUnsummon();

            _gauntletIcicles.clear();

            for (ObjectGuid const& guid : _gauntletEnemies)
                if (Creature* enemy = instance->GetCreature(guid))
                    enemy->DespawnOrUnsummon();

            _gauntletEnemies.clear();
            _gauntletPendingDeaths.clear();
            _gauntletSecondReached = false;
            _gauntletTunnelReached = false;
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (type != DATA_GAUNTLET)
                return;

            if (data == IN_PROGRESS)
            {
                if (_gauntletState != NOT_STARTED ||
                    GetBossState(DATA_GARFROST) != DONE ||
                    GetBossState(DATA_ICK) != DONE ||
                    GetBossState(DATA_TYRANNUS) != NOT_STARTED)
                    return;

                _gauntletState = IN_PROGRESS;
                _gauntletPhase = 0;
                _icicleTimer = 4000;
            }
            else if (data == DONE || data == NOT_STARTED)
            {
                _gauntletState = data;
                _gauntletPhase = 0;
                ClearGauntletIcicles();
            }
        }

        void Update(uint32 diff) override
        {
            UpdateEnding(diff);
            if (_gauntletState != IN_PROGRESS)
                return;

            if (GetBossState(DATA_TYRANNUS) == IN_PROGRESS ||
                GetBossState(DATA_TYRANNUS) == DONE)
            {
                SetData(DATA_GAUNTLET, DONE);
                return;
            }

            Player* gauntletPlayer = nullptr;
            bool livingPlayer = false;
            bool& secondAmbush = _gauntletSecondReached;
            bool& tunnelEntrance = _gauntletTunnelReached;

            Map::PlayerList const& players = instance->GetPlayers();

            for (auto const& reference : players)
            {
                Player* player = reference.getSource();

                if (!player || !player->IsAlive() ||
                    player->isGameMaster())
                    continue;

                livingPlayer = true;
                if (!gauntletPlayer)
                    gauntletPlayer = player;

                if (player->GetDistance(928.43f, -29.31f, 589.0f) < 45.0f)
                    secondAmbush = true;

                if (player->GetDistance(953.161f, -106.254f, 594.972f) < 35.0f)
                    tunnelEntrance = true;
            }

            if (!livingPlayer)
            {
                SetData(DATA_GAUNTLET, NOT_STARTED);
                return;
            }

            auto announce = [&](uint8 group)
            {
                if (Creature* voice = gauntletPlayer->SummonCreature(
                    990001,
                    gauntletPlayer->GetPositionX(),
                    gauntletPlayer->GetPositionY(),
                    gauntletPlayer->GetPositionZ(),
                    0.0f, TEMPSUMMON_TIMED_DESPAWN, 15000))
                {
                    voice->SetReactState(REACT_PASSIVE);
                    voice->SetDisplayId(11686);
                    voice->SetFlag(UNIT_FIELD_FLAGS,
                        UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                    voice->AI()->Talk(group);
                }
            };

            auto spawnEnemy = [&](uint32 entry, Position const& pos)
            {
                Creature* enemy = gauntletPlayer->SummonCreature(
                    entry, pos.GetPositionX(), pos.GetPositionY(),
                    pos.GetPositionZ(), pos.GetOrientation(),
                    TEMPSUMMON_MANUAL_DESPAWN, 0);

                if (enemy)
                {
                    enemy->setActive(true);
                    _gauntletEnemies.push_back(enemy->GetGUID());
                    _gauntletPendingDeaths.push_back(enemy->GetGUID());
                }

                return enemy;
            };

            auto waveDefeated = [&]()
            {
                return _gauntletPendingDeaths.empty();
            };

            if (_gauntletPhase == 0)
            {
                announce(0);

                static Position const firstWave[10] =
                {
                    {950.61f, 50.91f, 567.85f, 1.82f},
                    {949.05f, 61.18f, 566.60f, 1.73f},
                    {919.733f, 89.0972f, 558.959f, 3.85718f},
                    {911.936f, 63.3542f, 547.698f, 3.735f},
                    {909.356f, 83.1684f, 551.717f, 3.57792f},
                    {920.946f, 69.1667f, 557.594f, 3.1765f},
                    {879.464f, 41.1997f, 521.394f, 3.735f},
                    {885.715f, 65.5156f, 533.631f, 3.85718f},
                    {876.884f, 61.0139f, 527.715f, 3.57792f},
                    {889.49f, 45.2865f, 527.233f, 3.97935f}
                };

                static uint32 const entries[10] =
                {
                    36892, 36892, 36840, 36840, 36893,
                    36893, 36840, 36840, 36893, 36893
                };

                for (uint8 i = 0; i < 10; ++i)
                    if (Creature* enemy = spawnEnemy(entries[i], firstWave[i]))
                    {
                        if (i < 2)
                        {
                            Position destination = i == 0
                                ? Position(915.10f, 75.31f, 553.81f, 3.75f)
                                : Position(883.15f, 54.6254f, 528.5f, 3.75f);

                            enemy->SetHomePosition(destination);
                            enemy->SetWalk(false);
                            enemy->GetMotionMaster()->MovePoint(0, destination);
                        }
                    }

                _gauntletPhase = 1;
            }

            if (_gauntletPhase == 1 &&
                waveDefeated() && (secondAmbush || tunnelEntrance))
            {
                announce(1);

                static Position const secondWave[6] =
                {
                    {927.11f, -72.60f, 592.2f, 1.52f},
                    {922.92f, -72.64f, 592.3f, 1.52f},
                    {930.46f, -72.57f, 592.1f, 1.52f},
                    {934.52f, -72.52f, 592.1f, 1.52f},
                    {934.57f, -77.66f, 592.2f, 1.52f},
                    {927.15f, -77.07f, 592.2f, 1.52f}
                };

                for (uint8 i = 0; i < 6; ++i)
                    if (Creature* enemy = spawnEnemy(
                        i < 4 ? 36841 : 36842, secondWave[i]))
                    {
                        Position destination(
                            secondWave[i].GetPositionX(),
                            secondWave[i].GetPositionY() + 26.0f,
                            591.2f, 1.52f);

                        enemy->SetHomePosition(destination);
                        enemy->SetWalk(false);
                        enemy->GetMotionMaster()->MovePoint(0, destination);
                    }

                _gauntletPhase = 2;
            }

            if (_gauntletPhase == 2 &&
                waveDefeated() && tunnelEntrance)
            {
                announce(2);
                _gauntletPhase = 3;
                _icicleTimer = 1000;
            }

}

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_ICICLE_ACTIVE:
                    return _gauntletState == IN_PROGRESS && _gauntletPhase == 3;
                case DATA_GAUNTLET:
                    return _gauntletState;
                case DATA_TEAM_IN_INSTANCE:
                    return _teamInInstance;
                default:
                    break;
            }

            return 0;
        }

        ObjectGuid GetGuidData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_GARFROST:
                    return _garfrostGUID;
                case DATA_KRICK:
                    return _krickGUID;
                case DATA_ICK:
                    return _ickGUID;
                case DATA_TYRANNUS:
                    return _tyrannusGUID;
                case DATA_RIMEFANG:
                    return _rimefangGUID;
                case DATA_TYRANNUS_EVENT:
                    return _tyrannusEventGUID;
                case DATA_JAINA_SYLVANAS_1:
                    return _jainaOrSylvanas1GUID;
                case DATA_JAINA_SYLVANAS_2:
                    return _jainaOrSylvanas2GUID;
                default:
                    break;
            }

            return ObjectGuid::Empty;
        }

        bool CheckRequiredBosses(uint32 bossId, uint32 entry, Player const* player = NULL) const override
        {
            switch (bossId)
            {
                case DATA_ICK:
                    if (GetBossState(DATA_GARFROST) != DONE)
                        return false;
                    break;
                default:   
                    break;
            }
            return true;
        }

        private:
            ObjectGuid _garfrostGUID;
            ObjectGuid _krickGUID;
            ObjectGuid _ickGUID;
            ObjectGuid _tyrannusGUID;
            ObjectGuid _rimefangGUID;

            ObjectGuid _tyrannusEventGUID;
            ObjectGuid _jainaOrSylvanas1GUID;
            ObjectGuid _jainaOrSylvanas2GUID;
            ObjectGuid uiIceWall;
            uint32 _teamInInstance;
            uint32 _gauntletState;
            uint8 _gauntletPhase;
            uint32 _icicleTimer;
            std::list<ObjectGuid> _gauntletIcicles;
            std::list<ObjectGuid> _gauntletEnemies;
            std::list<ObjectGuid> _gauntletPendingDeaths;
            bool _gauntletSecondReached = false;
            bool _gauntletTunnelReached = false;
            std::list<ObjectGuid> _endingSlaves;
            ObjectGuid _endingFaction;
            ObjectGuid _endingSlaveLeader;
            ObjectGuid _endingDragon;
            ObjectGuid _endingBarrier;
            ObjectGuid _endingGate;
            uint8 _endingPhase = 0;
            uint32 _endingTimer = 0;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_pit_of_saron_InstanceScript(map);
    }
};

void AddSC_instance_pit_of_saron()
{
    new instance_pit_of_saron();
}
