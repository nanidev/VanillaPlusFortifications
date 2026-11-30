// Every spike trap on this client. EOnFrame is not reliable for decoration-only work, so MissionGameplay.OnUpdate walks this list once per frame.
class VPF_TrapClientState
{
	protected static ref array<VPF_SpikeTrap> s_Traps;

	static void Register(VPF_SpikeTrap trap)
	{
		if (!s_Traps)
			s_Traps = new array<VPF_SpikeTrap>;

		if (s_Traps.Find(trap) == -1)
			s_Traps.Insert(trap);
	}

	static void Unregister(VPF_SpikeTrap trap)
	{
		if (!s_Traps)
			return;

		int index = s_Traps.Find(trap);
		if (index != -1)
			s_Traps.Remove(index);
	}

	static void Update()
	{
		if (VPF_ClientState.s_Closing || !s_Traps)
			return;

		for (int i = s_Traps.Count() - 1; i >= 0; i--)
		{
			VPF_SpikeTrap trap = s_Traps.Get(i);
			if (trap)
				trap.ClientUpdate();
			else
				s_Traps.Remove(i);
		}
	}
}

// A bundle of sharpened stakes. It is armed the moment it is placed, hurts what walks into it and wears out with every hit.
// Damage values, targets and wear come from Config.json (SpikeTrap section), the module toggle is Modules.EnableSpikeTrap.
class VPF_SpikeTrap extends TrapBase
{
	protected const int VPF_SPIKE_COUNT = 8;
	// Sharpened stick model: 0.89 m long, the point is on the +Y end and the model origin sits 0.328 m above the butt end
	protected const float VPF_STICK_BASE_LENGTH = 0.89;
	protected const float VPF_STICK_BASE_OFFSET = 0.328;
	// The plank pile is shrunk to this size once it lies on the ground, so the stakes read as driven into the earth instead of standing on a pile
	protected const float VPF_TRAP_SCALE = 0.5;

	protected ref array<Object> m_VPF_Spikes;
	protected vector m_VPF_DrawnPos;
	protected vector m_VPF_DrawnAx;
	protected vector m_VPF_DrawnAz;
	protected int m_VPF_LastHitTime = 0;
	protected Object m_VPF_LastVictim;

	void VPF_SpikeTrap()
	{
		// Damage is applied by OnSteppedOn from the config, not by the vanilla SnapOnObject
		m_DamagePlayers = 0;
		m_DamageOthers = 0;
		m_DefectRate = 0;
		m_InitWaitTime = 0.0;
		m_AnimationPhaseGrounded = "";
		m_AnimationPhaseSet = "";
		m_AnimationPhaseTriggered = "";
	}

	override void EEInit()
	{
		super.EEInit();

		if (!GetGame().IsDedicatedServer())
			VPF_TrapClientState.Register(this);
	}

	override void EEDelete(EntityAI parent)
	{
		VPF_TrapClientState.Unregister(this);
		ClearSpikes();
		super.EEDelete(parent);
	}

	void ~VPF_SpikeTrap()
	{
		VPF_TrapClientState.Unregister(this);
	}

	// A spike trap stays armed, so it can be picked up at any time (it simply disarms while carried)
	override bool IsTakeable()
	{
		return true;
	}

	override bool IsDeployable()
	{
		return true;
	}

	override bool CanBePlaced(Man player, vector position)
	{
		if (!VPF_Modules.IsEnabled("SpikeTrap"))
			return false;

		PlayerBase pb = PlayerBase.Cast(player);
		if (!GetGame().IsDedicatedServer() && pb && pb.GetHologramLocal() && pb.GetHologramLocal().IsColliding())
			return false;

		return super.CanBePlaced(player, position);
	}

	// Ghost size: the hologram model is the 4.1 m long fence-kit pile, squeezed down to the size of the trap
	vector GetPlacementGhostScale()
	{
		return Vector(VPF_Cfg.GetFloat(GetType(), "vpfGhostScaleX", 0.32), VPF_Cfg.GetFloat(GetType(), "vpfGhostScaleY", 0.36), VPF_Cfg.GetFloat(GetType(), "vpfGhostScaleZ", 1.5));
	}

	override void OnPlacementComplete(Man player, vector position = "0 0 0", vector orientation = "0 0 0")
	{
		super.OnPlacementComplete(player, position, orientation);

		if (GetGame().IsServer())
			StartActivate(PlayerBase.Cast(player));
	}

	override void CreateTrigger()
	{
		super.CreateTrigger();

		if (!m_TrapTrigger)
			return;

		m_TrapTrigger.SetOrientation(GetOrientation());
		m_TrapTrigger.SetExtents("-0.4 -0.05 -0.3", "0.4 0.5 0.3");
		m_TrapTrigger.SetParentObject(this);
	}

	override void OnItemLocationChanged(EntityAI old_owner, EntityAI new_owner)
	{
		super.OnItemLocationChanged(old_owner, new_owner);

		if (GetGame().IsServer() && new_owner && m_IsActive)
			SetInactive(false);
	}

	// Dropping the trap must not spring it
	override void OnTriggeredByFall(Contact extra)
	{
	}

	override void EEHealthLevelChanged(int oldLevel, int newLevel, string zone)
	{
		super.EEHealthLevelChanged(oldLevel, newLevel, zone);

		if (GetGame().IsServer() && newLevel == GameConstants.STATE_RUINED)
		{
			SetInactive();
			// A trap worn down or shot to pieces is gone, it does not stay behind as a ruined item
			GetGame().GetCallQueue(CALL_CATEGORY_GAMEPLAY).CallLater(RemoveRuinedTrap, 200, false);
		}
	}

	protected void RemoveRuinedTrap()
	{
		DeleteSafe();
	}

	protected bool IsVictimAffected(EntityAI victim)
	{
		VPFSpikeTrapConfig cfg = VPFConfig.Get().SpikeTrap;

		if (victim.IsInherited(PlayerBase))
			return cfg.AffectPlayers;

		if (victim.IsInherited(ZombieBase))
			return cfg.AffectZombies;

		if (victim.IsInherited(AnimalBase))
			return cfg.AffectAnimals;

		if (victim.IsInherited(CarScript))
			return cfg.AffectVehicles;

		return false;
	}

	override void OnSteppedOn(EntityAI victim)
	{
		if (!victim || !VPF_Modules.IsEnabled("SpikeTrap") || !IsVictimAffected(victim))
			return;

		if (GetGame().IsServer())
		{
			if (!victim.GetAllowDamage())
				return;

			if (victim.IsInherited(CarScript))
			{
				Param1<EntityAI> params = new Param1<EntityAI>(victim);
				m_UpdateTimer.Run(UPDATE_TIMER_INTERVAL, this, "OnUpdate", params, true);
				return;
			}

			int now = GetGame().GetTime();
			float cooldown = VPFConfig.Get().SpikeTrap.HitCooldownSeconds * 1000.0;
			if (victim == m_VPF_LastVictim && (now - m_VPF_LastHitTime) < cooldown)
				return;

			m_VPF_LastVictim = victim;
			m_VPF_LastHitTime = now;

			HurtLivingVictim(victim);
			Wear();
		}
		else if (!GetGame().IsHeadlessOrDedicatedServer())
		{
			if (victim.IsInherited(PlayerBase))
				victim.SpawnDamageDealtEffect();
		}
	}

	protected void HurtLivingVictim(EntityAI victim)
	{
		VPFSpikeTrapConfig cfg = VPFConfig.Get().SpikeTrap;

		PlayerBase player = PlayerBase.Cast(victim);
		if (player)
		{
			string leg = "LeftLeg";
			if (Math.RandomIntInclusive(0, 1) == 1)
				leg = "RightLeg";

			if (cfg.PlayerLegDamage > 0)
				player.DecreaseHealth(leg, "Health", cfg.PlayerLegDamage);

			if (cfg.PlayerHealthDamage > 0)
				player.DecreaseHealth("", "Health", cfg.PlayerHealthDamage);

			if (cfg.PlayerShockDamage > 0)
				player.DecreaseHealth("", "Shock", cfg.PlayerShockDamage);

			if (cfg.CauseBleeding && Math.RandomFloat01() < cfg.BleedChance && player.GetBleedingManagerServer())
			{
				int pick = Math.RandomIntInclusive(0, PlayerBase.m_BleedingSourcesLow.Count() - 1);
				player.GetBleedingManagerServer().AttemptAddBleedingSourceBySelection(PlayerBase.m_BleedingSourcesLow[pick]);
			}

			return;
		}

		if (cfg.CreatureDamage > 0)
			victim.DecreaseHealth("", "Health", cfg.CreatureDamage);
	}

	// Car tyres are checked while the vehicle is inside the trigger, the closest healthy wheel gets punctured
	override void OnUpdate(EntityAI victim)
	{
		if (!victim || !victim.IsInherited(CarScript))
			return;

		EntityAI wheel = GetClosestCarWheel(victim);
		if (!wheel)
			return;

		wheel.ProcessDirectDamage(DamageType.CLOSE_COMBAT, this, "", "BearTrapHit_CarWheel", "0 0 0", 1);

		if (m_UpdateTimer && m_UpdateTimer.IsRunning())
			m_UpdateTimer.Stop();

		Synch(victim);
		Wear();
	}

	override void OnSteppedOut(EntityAI victim)
	{
		if (victim && victim.IsInherited(CarScript) && m_UpdateTimer && m_UpdateTimer.IsRunning())
			m_UpdateTimer.Stop();
	}

	protected void Wear()
	{
		float wear = VPFConfig.Get().SpikeTrap.WearPerHit;
		if (wear > 0)
			DecreaseHealth("", "", wear);
	}

	// The stakes are client-only props placed over the model, so they do not cost server resources or network traffic
	void ClientUpdate()
	{
		if (GetGame().IsDedicatedServer())
			return;

		// Carried in the hands the trap looks exactly like the placed one (same pile size, same stakes). Anywhere else in an inventory it is not drawn at all.
		PlayerBase holder = PlayerBase.Cast(GetHierarchyParent());
		bool inHands = holder && holder.GetItemInHands() == this;

		if ((GetHierarchyParent() && !inHands) || IsRuined())
		{
			ClearSpikes();
			if (GetHierarchyParent() && Math.AbsFloat(GetScale() - 1.0) > 0.001)
				SetScale(1.0);
			return;
		}

		// SetScale is dropped whenever the orientation is set, so it is re-applied here
		if (Math.AbsFloat(GetScale() - VPF_TRAP_SCALE) > 0.001)
		{
			SetScale(VPF_TRAP_SCALE);
			m_VPF_DrawnPos = "0 0 0";
		}

		vector mat[4];
		GetTransform(mat);
		vector ax = mat[0].Normalized();
		vector az = mat[2].Normalized();

		if (m_VPF_Spikes && m_VPF_Spikes.Count() > 0)
		{
			if (vector.Distance(mat[3], m_VPF_DrawnPos) < 0.001 && vector.Distance(ax, m_VPF_DrawnAx) < 0.0005 && vector.Distance(az, m_VPF_DrawnAz) < 0.0005)
				return;
		}
		else
		{
			m_VPF_Spikes = new array<Object>;
			for (int i = 0; i < VPF_SPIKE_COUNT; i++)
				m_VPF_Spikes.Insert(GetGame().CreateObjectEx("VPF_PropSharpStick", GetPosition(), ECE_LOCAL));
		}

		m_VPF_DrawnPos = mat[3];
		m_VPF_DrawnAx = ax;
		m_VPF_DrawnAz = az;
		LayoutSpikes(mat);
	}

	// The plank pile is 1.3 m long, 0.3 m high and 0.27 m wide before VPF_TRAP_SCALE (origin on the ground in the middle).
	// Each stake is a sharpened stick with its butt driven well into the ground: over half of it is buried and only about 0.3 m of point shows.
	protected void LayoutSpikes(vector mat[4])
	{
		vector ax = mat[0].Normalized();
		vector ay = mat[1].Normalized();
		vector az = mat[2].Normalized();

		for (int i = 0; i < m_VPF_Spikes.Count(); i++)
		{
			Object spike = m_VPF_Spikes.Get(i);
			if (!spike)
				continue;

			float side = 1.0;
			if ((i % 2) == 0)
				side = -1.0;

			float along = ((-0.27 + (0.54 * i / (VPF_SPIKE_COUNT - 1)))) + (0.02 * DecorRandom(i, 1));
			float tilt = (12.0 + (6.0 * DecorRandom(i, 2))) * Math.DEG2RAD;
			float visibleLength = 0.3 + (0.05 * DecorRandom(i, 3));
			float buriedLength = 0.46 + (0.04 * DecorRandom(i, 7));
			float scaleLength = (visibleLength + buriedLength) / VPF_STICK_BASE_LENGTH;
			float thickness = 1.6 + (0.2 * DecorRandom(i, 4));

			vector upDir = ((ay * Math.Cos(tilt)) + (az * (side * Math.Sin(tilt))) + (ax * (0.06 * DecorRandom(i, 5)))).Normalized();
			vector sideDir = (ax - (upDir * vector.Dot(ax, upDir))).Normalized();
			vector fwdDir = (az - (upDir * vector.Dot(az, upDir)) - (sideDir * vector.Dot(az, sideDir))).Normalized();

			float spin = Math.PI * DecorRandom(i, 6);
			float cosSpin = Math.Cos(spin);
			float sinSpin = Math.Sin(spin);

			vector groundPoint = mat[3] + (ax * along) + (az * (side * 0.05));

			vector spikeMat[4];
			spikeMat[0] = ((sideDir * cosSpin) + (fwdDir * sinSpin)) * thickness;
			spikeMat[1] = upDir * scaleLength;
			spikeMat[2] = ((fwdDir * cosSpin) - (sideDir * sinSpin)) * thickness;
			spikeMat[3] = groundPoint + (upDir * ((VPF_STICK_BASE_OFFSET * scaleLength) - buriedLength));
			spike.SetTransform(spikeMat);
		}
	}
	void ClearSpikes()
	{
		if (!m_VPF_Spikes)
			return;

		if (VPF_ClientState.s_Closing)
		{
			m_VPF_Spikes = null;
			return;
		}

		foreach (Object spike : m_VPF_Spikes)
		{
			if (spike)
				GetGame().ObjectDelete(spike);
		}

		m_VPF_Spikes = null;
	}

	// Deterministic pseudo random value in -1..1 so every client sees the same hand-made irregularities
	protected float DecorRandom(int index, int channel)
	{
		float seed = Math.Sin((index * 12.9898) + (channel * 78.233)) * 43758.5453;
		return ((seed - Math.Floor(seed)) * 2.0) - 1.0;
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionTogglePlaceObject);
		AddAction(ActionDeployObject);
	}
}
