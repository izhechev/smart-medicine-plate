import { GroupThresholdComponent } from "./GroupThresholdComponent";

export const GroupSidebarComponent = (props: {
    group: PlateGroup | undefined;
}) => {
    if (!props.group) {
        return <div>No plate group found.</div>;
    }

    return (
        <div className="grid gap-8">
            <a
                className="btn btn-ghost h-full p-1 gap-0"
                href={`/plategroups/${props.group.id}`}
            >
                <h1 className="text-xl font-semibold w-full text-start">
                    {props.group.name}
                </h1>
                <p className="text-base font-normal w-full text-start">
                    {props.group.description}
                </p>
            </a>
            <div>
                <h2 className="text-md font-semibold">Thresholds</h2>
                <hr className="mb-2 border-[1.5px]" />
                <GroupThresholdComponent
                    groupThreshold={props.group.threshold}
                />
            </div>
            <div>
                {props.group.plates?.length !== 0 && (
                    <>
                        <h2 className="text-md font-semibold">
                            Plates in this group
                        </h2>
                        <hr className="mb-2 border-[1.5px]" />
                        <div className="grid gap-4">
                            {props.group.plates?.map((plate) => (
                                <div key={plate.id}>
                                    <a
                                        className="btn w-full justify-start"
                                        href={`/plates/${plate.id}`}
                                    >
                                        <div>
                                            <h3 className="text-left">
                                                {plate.name}
                                            </h3>
                                            <p className="text-left text-sm text-gray-600">
                                                IMEI: {plate.imei}
                                            </p>
                                        </div>
                                    </a>
                                </div>
                            ))}
                        </div>
                    </>
                )}
            </div>
        </div>
    );
};
