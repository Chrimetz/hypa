hypa_old=~/ptx-analyser/build_old/hypa
hypa_new=~/ptx-analyser/build_new/hypa
ptx_dir=~/ptx-analyser/resources/all_ptx/PTX/*

for i in {0..10}
do
    cd old;
    mkdir run_$i;
    cd run_$i;
    for f in $ptx_dir; do
        $hypa_old -csv $f;
        echo $f;
    done

    cd ../..;
    cd new;
    mkdir run_$i;
    cd run_$i;
    for f in $ptx_dir; do
        $hypa_new -csv $f;
        echo $f;
    done
    cd ../..
done