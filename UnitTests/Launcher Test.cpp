#include "pch.h"

#include "Launcher.h"

namespace siege_lab
{

	constexpr double kTolerance = 1e-4;

	TEST(Launcher, ZeroAzimuthHasNoZComponent)
	{
		Launcher launcher;
		launcher.SetYaw(0.0);
		launcher.SetPitch(30.0);

		cyclone::Vector3 direction = launcher.GetDirection();

		EXPECT_NEAR(0.8660, direction.x, kTolerance);
		EXPECT_NEAR(0.5000, direction.y, kTolerance);
		EXPECT_NEAR(0.0000, direction.z, kTolerance);
	}

	TEST(Launcher, DirectionIsNormalized)
	{
		Launcher launcher;

		launcher.SetYaw(30.0);
		launcher.SetPitch(30.0);
		cyclone::Vector3 first = launcher.GetDirection();

		launcher.SetYaw(-30.0);
		launcher.SetPitch(45.0);
		cyclone::Vector3 second = launcher.GetDirection();

		EXPECT_NEAR(0.7500, first.x, kTolerance);
		EXPECT_NEAR(0.5000, first.y, kTolerance);
		EXPECT_NEAR(0.4330, first.z, kTolerance);
		EXPECT_NEAR(1.0, first.magnitude(), kTolerance);

		EXPECT_NEAR(0.6124, second.x, kTolerance);
		EXPECT_NEAR(0.7071, second.y, kTolerance);
		EXPECT_NEAR(-0.3536, second.z, kTolerance);
		EXPECT_NEAR(1.0, second.magnitude(), kTolerance);
	}

	TEST(Launcher, ParametersAreClamped)
	{
		Launcher launcher;

		launcher.SetYaw(45.0);
		launcher.SetPitch(-10.0);
		launcher.SetSpeed(30.0);

		EXPECT_NEAR(30.0, launcher.GetYaw(), kTolerance);
		EXPECT_NEAR(5.0, launcher.GetPitch(), kTolerance);
		EXPECT_NEAR(22.0, launcher.GetSpeed(), kTolerance);
	}

	TEST(Launcher, AimIsIndependentFromCamera)
	{
		Launcher launcher;
		launcher.SetYaw(20.0);
		launcher.SetPitch(30.0);
		double camera_yaw = 0.0;

		cyclone::Vector3 before = launcher.GetDirection();
		camera_yaw = 120.0;
		cyclone::Vector3 after = launcher.GetDirection();

		EXPECT_NEAR(120.0, camera_yaw, kTolerance);
		EXPECT_NEAR(0.8138, before.x, kTolerance);
		EXPECT_NEAR(0.5000, before.y, kTolerance);
		EXPECT_NEAR(0.2962, before.z, kTolerance);
		EXPECT_NEAR(before.x, after.x, kTolerance);
		EXPECT_NEAR(before.y, after.y, kTolerance);
		EXPECT_NEAR(before.z, after.z, kTolerance);
	}

	TEST(Launcher, SelectsConcreteProjectileKind)
	{
		Launcher launcher;
		launcher.SetSpeed(16.0);
		LauncherInput press_two;
		press_two.select_heavy = true;
		LauncherInput press_one;
		press_one.select_standard = true;

		launcher.Update(press_two, 1.0 / 60.0);
		ShotSettings heavy_shot = launcher.GetShotSettings();
		launcher.Update(press_one, 1.0 / 60.0);
		ShotSettings standard_shot = launcher.GetShotSettings();

		EXPECT_EQ(ProjectileKind::kHeavy, heavy_shot.projectile_kind);
		EXPECT_EQ(ProjectileKind::kStandard, standard_shot.projectile_kind);
		EXPECT_NEAR(16.0, heavy_shot.speed, kTolerance);
		EXPECT_NEAR(16.0, standard_shot.speed, kTolerance);
		EXPECT_NEAR(heavy_shot.direction.x, standard_shot.direction.x, kTolerance);
		EXPECT_NEAR(heavy_shot.direction.y, standard_shot.direction.y, kTolerance);
		EXPECT_NEAR(heavy_shot.direction.z, standard_shot.direction.z, kTolerance);
	}

}  