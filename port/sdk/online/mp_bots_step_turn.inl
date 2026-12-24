// Part of mp_bots.cpp, a step of a bot's turn (mp_bots_now.inl). Turning there, as a hand on a stick does.
void s_bot_now::turn()
{
    // Turn toward the aim point quickly when far off and ever more gently as the crosshair arrives, instead of
    // sweeping at full speed and stopping dead on it.
    max_step = skill.aim_turn_rate * dt;
    float close_frac = clampf(skill.aim_gain * dt, 0.0f, 0.9f);
    float d_yaw = clampf(angle_diff(brain.yaw, desired_yaw) * close_frac, -max_step, max_step);
    float d_pitch = clampf((desired_pitch - brain.pitch) * close_frac, -max_step * 0.85f, max_step * 0.85f);
    brain.yaw = wrap_yaw(brain.yaw + d_yaw);
    brain.pitch = clampf(brain.pitch + d_pitch, -1.40f, 1.40f);
}
