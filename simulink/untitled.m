clear
close all
clc

R = 1*10^3; % [ohm]
C = 0.1*10^-6; % [F]

f_b = 1./(2 .* pi .* R .* C);

f = logspace(-2, 3);

H_mag = -10*log(1+(f./f_b).^2);
H_ang = -(180/pi).*atan2(f./f_b, 1);

semilogx(f, H_mag);
title('Frequency vs. Amplitude');
xlabel('Frequency [dB]');
ylabel('Amplitude ');

figure
semilogx(f, H_ang);
title('Frequency vs. Phase');
xlabel('Frequency [dB]');
ylabel('Angle [deg]')