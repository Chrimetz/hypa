root_dir=~/ptx-analyser/Experimentalruns;
old_hypa=$root_dir/old/*;
new_hypa=$root_dir/new/*;

for dir in $new_hypa; 
do
    cd $dir;
    awk '(NR == 1) || (FNR > 1)' *.txt > combined.csv
done