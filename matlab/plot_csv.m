%close all

%choose file by changing index
file_index = 2;
csv_files = dir('*.csv');
csv_file = csv_files(file_index).name;
csv = csvread(csv_file);
scrsz = get(groot,'ScreenSize'); % [left bottom width height]

% calibration (quick and dirty): get avg of all samples and substract from all samples
for i = 1 : 1 : 7
    avg = mean(csv(:,i));
    csv(:,i) = csv(:,i) - avg;
end;

% calculate integration of signal between two zero crossings
for i = 5 : 1 : 7
    
    integr = 1:2;
    prevv = 0;
    startv = 1;
    k = 1;
    
    for j = 1 : 1 : length(csv(:,i))
        currentv = csv(j,i);
        % if signal crosses zero
        if (currentv > 0 && prevv <= 0) || (currentv < 0 && prevv >= 0)
            sumv = sum(csv(startv:j,i));
            
            %fprintf('Zero point %f\n', j);
            
            if abs(sumv) > 500
                integr(k) = abs(sumv);
                %fprintf('Integral (%.0f-%.0f) %f\n', startv, j, integr(k));
                k = k + 1;
            end;
            
            startv = j;
        end;
        prevv = currentv;
    end;
    fprintf('Average area for %.0f = %f\n', i, mean(integr));
end;



figure('Name',strcat('Accelerometers (', csv_file ,')'),'Position',[0.02*scrsz(3) 0.2*scrsz(4) 0.45*scrsz(3) 0.6*scrsz(4)], 'NumberTitle', 'off');
hold on;
plot(csv(:,1), csv(:,2));
plot(csv(:,1), csv(:,3));
plot(csv(:,1), csv(:,4));
legend('Acc 1', 'Acc 2', 'Acc 3');

figure('Name',strcat('Gyroscopes (', csv_file ,')'),'Position',[0.5*scrsz(3) 0.2*scrsz(4) 0.45*scrsz(3) 0.6*scrsz(4)], 'NumberTitle', 'off');
hold on;
plot(csv(:,1), csv(:,5));
plot(csv(:,1), csv(:,6));
plot(csv(:,1), csv(:,7));
legend('Gyro 1', 'Gyro 2', 'Gyro 3');